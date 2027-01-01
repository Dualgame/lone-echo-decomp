#!/usr/bin/env python3
"""Build loneecho.exe from source and compare its SHA-256 with the shipped one.

    python tools/build.py            everything: check, fetch, compile, link, verify
    python tools/build.py check      are compiler, SDKs and libraries there?
    python tools/build.py fetch      download and patch the open-source dependencies
    python tools/build.py compile    compile what changed
    python tools/build.py link       link, fill in the name hashes, stamp, compare

Runs on 64-bit Windows with Python 3.10 or later, standard library only. Where the compiler and the
SDKs are expected: README.md. Output goes to build/.
"""
from __future__ import annotations

import argparse
import concurrent.futures
import csv
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff  # noqa: E402
import finish  # noqa: E402
import implib  # noqa: E402
import tables  # noqa: E402
import third_party  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / 'build'
LOAD_CONFIG = ('member', 'LIBCMT~loadcfg.obj')       # link.exe asks for this object itself, after all others


# ---------------------------------------------------------------- what the builder supplies

def places(sdk: Path) -> dict:
    return dict(msvc=sdk / 'msvc-14.0.24215', msvc_u1=sdk / 'msvc-14.0.23506', winsdk=sdk / 'winsdk-10.0.14393', winsdk81=sdk / 'winsdk-8.1',
                ucrt10240=sdk / 'ucrt-10.0.10240', wwise=sdk / 'wwise-2015.1.5', lib=sdk / 'lib')


def check(sdk: Path) -> None:
    """Compare the supplied files with config/inputs.sha256."""
    lines = (ROOT / 'config/inputs.sha256').read_text().splitlines()
    missing, other = [], []
    for line in lines:
        digest, name = line.split(' *', 1)
        path = sdk / name
        if not path.exists():
            missing.append(name)
        elif hashlib.sha256(path.read_bytes()).hexdigest() != digest:
            other.append(name)
    for title, names in (('missing', missing), ('another version', other)):
        for name in names[:20]:
            print(f'  {title}: {name}')
        if len(names) > 20:
            print(f'  ... and {len(names) - 20} more')
    if missing or other:
        raise SystemExit(f'{sdk}: {len(missing)} files missing, {len(other)} files of another version. See README.md, "What you need".')
    if subprocess.run([str(sdk / 'msvc-14.0.24215/bin/amd64/cl.exe')], capture_output=True).returncode == 0xC0000135:
        raise SystemExit('cl.exe does not start: install the Visual C++ 2015-2022 Redistributable (x64), https://aka.ms/vs/17/release/vc_redist.x64.exe')
    print(f'compiler, SDKs and libraries: {len(lines)} files, all as expected')


# ---------------------------------------------------------------- compile

def environment(tools: Path, include=(), lib=()) -> dict:
    env = {k: v for k, v in os.environ.items() if k.upper() not in ('CL', '_CL_', 'LINK', '_LINK_', 'LIBPATH', 'INCLUDE', 'LIB')}
    env.update(PATH=os.pathsep.join([str(tools / 'bin/amd64'), os.path.join(os.environ.get('SYSTEMROOT', r'C:\Windows'), 'System32')]),
               INCLUDE=os.pathsep.join(map(str, include)), LIB=os.pathsep.join(map(str, lib)), VSLANG='1033')
    return env


def response(path: Path, lines) -> str:
    path.write_text('\n'.join(f'"{x}"' if ' ' in x else x for x in lines) + '\n')
    return '@' + str(path)


def jobs_of(where: dict) -> list:
    """One job per object file: dict(source, object, flags, env, first, pch)"""
    spec, out = json.loads((ROOT / 'config/compile.json').read_text()), []
    root = ROOT.as_posix()

    def expand(flag, source=''):
        for key, value in dict(root=root, tables=(BUILD / 'tables').as_posix(), wwise=where['wwise'].as_posix(), dir=f'{root}/{os.path.dirname(source)}').items():
            flag = flag.replace('{%s}' % key, value)
        return flag
    sdk = where['winsdk'] / 'Include'
    env = environment(where['msvc'], [where['msvc'] / 'include', *(sdk / d for d in ('ucrt', 'shared', 'um', 'winrt'))])
    old = [where['ucrt10240'] / 'ucrt', *(where['winsdk81'] / 'Include' / d for d in ('um', 'shared', 'winrt'))]
    replaced = {source for lib in spec['libraries'] if lib.get('replaces_units') for source, _ in lib['files']}
    for source, number in spec['units'].items():
        if source not in replaced:
            stem = Path(source).with_suffix('')
            out.append(dict(source=source, object=BUILD / 'obj' / stem.parent / (stem.name + '.obj'), env=env,
                            flags=[*(expand(f, source) for f in spec['flag_sets'][number])]))
    for lib in spec['libraries']:
        env2 = environment(where[lib['compiler']], [where[lib['compiler']] / 'include', *old])
        folder = BUILD / 'lib' / lib['library']
        for source, name in lib['files']:
            o = BUILD / 'obj' / Path(source).with_suffix('.obj') if lib.get('replaces_units') else folder / name
            flags = [*map(expand, lib['flags']), '/Z7']
            pch, first = lib['pch'], False
            if pch:                                             # one file makes the precompiled header, so it is compiled first
                first = source == pch['made_by']
                flags += [('/Yc' if first else '/Yu') + pch['header'], f"/Fp{folder / 'x.pch'}"]
            out.append(dict(source=source, object=o, env=env2, flags=flags, first=first, pch=pch['made_by'] if pch and not first else None))
    return out


def compile_all(where: dict, workers: int) -> None:
    jobs, seen, t0 = jobs_of(where), {}, time.time()
    root = str(ROOT).lower() + '\\'

    def digest(job, files):
        h = hashlib.sha256('\n'.join(job['flags']).encode())
        if job.get('pch'):                                      # its headers count for every file that uses it
            h.update(job['pch'].encode())
            files = [*files, *json.loads(maker[job['pch']]['object'].with_suffix('.json').read_text())['files']]
        for f in files:
            if f not in seen:
                p = ROOT / f
                seen[f] = hashlib.sha256(p.read_bytes()).hexdigest() if p.exists() else ''
            h.update(f'{f} {seen[f]}\n'.encode())
        return h.hexdigest()

    maker = {job['source']: job for job in jobs if job.get('first')}

    def fresh(job):
        note = job['object'].with_suffix('.json')
        if not (note.exists() and job['object'].exists()) or job.get('pch') and not fresh(maker[job['pch']]):
            return False
        d = json.loads(note.read_text())
        return d['digest'] == digest(job, d['files'])

    def one(job):
        o, t = job['object'], time.time()
        o.parent.mkdir(parents=True, exist_ok=True)
        for old in (o, o.with_suffix('.json'), *([o.parent / 'x.pch'] if job.get('first') else [])):       # cl /Yc keeps a header that is there
            old.unlink(missing_ok=True)
        flags = ['/c', '/nologo', '/showIncludes', *job['flags']]
        if '/Zi' in job['flags']:
            flags.append(f"/Fd{o.with_suffix('.pdb')}")
        # forward slashes: cl makes the names of lambdas from the last parts of this path as it is written
        flags += [f'/Fo{o}', f"{ROOT.as_posix()}/{job['source']}"]
        cl = Path(job['env']['PATH'].split(os.pathsep)[0]) / 'cl.exe'
        r = subprocess.run([str(cl), response(o.with_suffix('.rsp'), flags)], cwd=o.parent, env=dict(job['env'], TMP=str(o.parent), TEMP=str(o.parent)),
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        text = r.stdout.decode('mbcs', 'replace')
        o.with_suffix('.pdb').unlink(missing_ok=True)
        if r.returncode:
            return job, time.time() - t, [x for x in text.splitlines() if re.search(r'error [A-Z]+\d', x)][:5] or [f'cl.exe ended with {r.returncode:#x}', text[-300:]]
        used = {os.path.normpath(x.strip()) for x in re.findall(r'(?m)^Note: including file:(.*)$', text)}
        files = sorted({x.lower()[len(root):] for x in used if x.lower().startswith(root)} | {job['source'].replace('/', '\\').lower()})
        o.with_suffix('.json').write_text(json.dumps(dict(digest=digest(job, files), files=files)))
        return job, time.time() - t, []

    todo = [j for j in jobs if not fresh(j)]
    print(f'compile: {len(jobs)} files, {len(todo)} to do, {workers} at a time', flush=True)
    bad = []
    with concurrent.futures.ThreadPoolExecutor(workers) as pool:
        for group in ([j for j in todo if j.get('first')], sorted((j for j in todo if not j.get('first')), key=lambda j: -(ROOT / j['source']).stat().st_size)):
            for n, f in enumerate(concurrent.futures.as_completed([pool.submit(one, j) for j in group]), 1):
                job, seconds, errors = f.result()
                if errors:
                    bad.append(job['source'])
                    print(f"  {job['source']}\n    " + '\n    '.join(errors), flush=True)
                elif n % 100 == 0:
                    print(f'  {n} of {len(group)}, {time.time() - t0:.0f} s', flush=True)
    if bad:
        raise SystemExit(f'{len(bad)} files do not compile')
    print(f'compile: done in {time.time() - t0:.0f} s')


# ---------------------------------------------------------------- link

def rows(name: str) -> list:
    with open(ROOT / 'config/link' / name, newline='') as f:
        return list(csv.DictReader(f, delimiter='\t'))


def link(where: dict) -> Path:
    """Microsoft's link.exe with the order lists of config/link/ (README.md, "How the link works")."""
    order, t0 = json.loads((ROOT / 'config/link/order.json').read_text()), time.time()
    out = BUILD / 'link'
    shutil.rmtree(out, ignore_errors=True)
    out.mkdir(parents=True, exist_ok=True)
    folds, moves, sums = {}, {}, {}
    for r in rows('folds.tsv'):
        folds.setdefault((r['kind'], r['object'].lower()), {})[int(r['section'])] = int(r['checksum'], 16)
    for r in rows('sections.tsv'):
        moves.setdefault(r['object'], {})[int(r['section'])] = (int(r['place']), r['name'], int(r['size']))
        if r['checksum']:
            sums.setdefault(r['object'], {})[int(r['section'])] = int(r['checksum'], 16)
    vtables = {r['folded']: r['kept'] for r in rows('vtables.tsv')}

    def own(tu: str) -> bytes:
        b = (BUILD / 'obj' / Path(tu).with_suffix('.obj')).read_bytes()
        try:
            move = moves.pop(tu, None)
            if tu in sums:
                move = coff.by_checksum(b, move, sums[tu])
            b = coff.put_first(b, folds.pop(('own', tu.lower()), {}))
            return coff.put_order(b, move) if move else b
        except ValueError as e:
            raise SystemExit(f'{tu}: {e}. The object is not the one the order lists were made for.')

    folders = [where['lib'], where['wwise'] / 'lib', where['msvc'] / 'lib/amd64', *(where['winsdk'] / 'Lib' / d / 'x64' for d in ('ucrt', 'um'))]

    def find(name: str) -> Path:
        p = next((p for p in (d / name for d in folders) if p.exists()), None)
        if p is None:
            raise SystemExit(f'library not found: {name}')
        return p
    packs = {}
    for lib in json.loads((ROOT / 'config/compile.json').read_text())['libraries']:
        packs[lib['library'].lower()] = {name.lower(): [(BUILD / 'lib' / lib['library'] / name).read_bytes()] for _, name in reversed(lib['files']) if not lib.get('replaces_units')}

    def member(x: str) -> bytes:
        lib, name = x.split('~')
        if lib.lower() not in packs:
            packs[lib.lower()] = coff.members(find(lib + '.lib').read_bytes())
        got = packs[lib.lower()].get(name.lower(), [])
        if len(got) != 1:
            raise SystemExit(f'{lib}.lib has {len(got)} members called {name}')
        try:
            return coff.put_tables(coff.put_first(got[0], folds.pop(('member', x.lower()), {})), vtables)
        except ValueError as e:
            raise SystemExit(f'{x}: {e}. This is not the library the order lists were made for.')

    # The objects ask for each other by made-up names, load$LIBRARY$NUMBER, so link.exe takes them in the order of the list.
    asks, files = {tuple(x): names for x, names in order['asks']}, {}
    for number, inside in order['segments'].items():
        parts = []
        for i, x in enumerate(map(tuple, inside)):
            b = own(x[1]) if x[0] == 'own' else member(x[1])
            name = '_load_config_used' if x == LOAD_CONFIG else f'load${number}${i}'
            b = coff.add_names(b, asks[x]) if x in asks else b
            parts.append((x[1] if x[0] == 'member' else Path(x[1]).stem + '.obj', b if x == LOAD_CONFIG else coff.add_mark(b, name), [name]))
        if inside[0][0] == 'member':
            rank = {n: i for i, n in enumerate(packs[inside[0][1].split('~')[0].lower()])}
            parts.sort(key=lambda p: rank[p[0].split('~')[1].lower()])
        files['segment', int(number)] = out / f'segment{number}.lib'
        files['segment', int(number)].write_bytes(coff.library(parts))
    made = json.loads((ROOT / 'config/link/implibs.json').read_text())
    for number, (lib, names, first) in order['blocks'].items():
        b, left = coff.import_block(implib.make(made[lib]) if lib in made else find(lib).read_bytes(), [n[6:] for n in names], first)
        if left:
            raise SystemExit(f'{lib} lacks {left}')
        files['block', int(number)] = out / f'block{number}.lib'
        files['block', int(number)].write_bytes(b)
    inputs = []
    for kind, x in order['line']:
        if kind == 'own':                                    # the one object on the command line: it asks for all others
            files[kind, x] = out / (Path(x).stem + '.obj')
            files[kind, x].write_bytes(coff.add_names(own(x), order['first_object_asks']))
        inputs.append(str(files[kind, x]))
    if folds or moves:
        raise SystemExit(f'not in this link: {[*folds, *moves][:5]}')

    env = environment(where['msvc'], lib=folders)
    flags = [*order['flags'], '/OUT:' + order['output'], '/MAP:own.map', '/PDB:own.pdb', *inputs]
    r = subprocess.run([str(where['msvc'] / 'bin/amd64/link.exe'), response(out / 'link.rsp', flags)], cwd=out, env=dict(env, TMP=str(out), TEMP=str(out)),
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = r.stdout.decode('mbcs', 'replace')
    (out / 'link.log').write_text(log)
    if r.returncode or not (out / order['output']).exists():
        raise SystemExit(f'link.exe ended with {r.returncode}\n' + '\n'.join([x for x in log.splitlines() if re.search(r'error [A-Z]+\d', x)][:15] or [log[-1500:]]))
    print(f'link: done in {time.time() - t0:.0f} s')
    return out / order['output']


def verify(linked: Path) -> bool:
    target = json.loads((ROOT / 'config/target.json').read_text())
    image, slots = finish.fill_hashes(linked.read_bytes())
    plain = hashlib.sha256(image).hexdigest()
    (BUILD / 'loneecho_unstamped.exe').write_bytes(image)
    image, count = finish.stamp(image, target)
    path, digest = BUILD / target['file'], hashlib.sha256(image).hexdigest()
    path.write_bytes(image)
    same = digest == target['sha256'] and len(image) == target['size']
    print(f'name hashes filled in: {slots}')
    print(f'SHA-256 before the stamps  {plain}')
    print(f'stamped: {count} bytes (link times and identity of the PDB, from config/target.json)')
    print(f'SHA-256 of our exe         {digest}')
    print(f'SHA-256 of the shipped exe {target["sha256"]}')
    print('MATCH: byte for byte the shipped loneecho.exe' if same else 'NO MATCH')
    (BUILD / 'result.json').write_text(json.dumps(dict(match=same, sha256=digest, expected=target['sha256'], size=len(image), sha256_before_stamps=plain, stamped_bytes=count), indent=1) + '\n')
    return same


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('step', nargs='?', default='all', choices=['all', 'check', 'fetch', 'compile', 'link'])
    p.add_argument('--sdk', type=Path, default=Path(os.environ.get('LE_SDK') or ROOT / 'sdk'), help='folder with compiler, SDKs and libraries (default: sdk/, or the variable LE_SDK)')
    p.add_argument('--jobs', type=int, default=os.cpu_count(), help='compiler processes at a time')
    a = p.parse_args()
    where, every = places(a.sdk.resolve()), a.step == 'all'
    if every or a.step == 'check':
        check(a.sdk)
    if every or a.step == 'fetch':
        third_party.fetch(ROOT, BUILD / 'downloads')
        tables.make(BUILD / 'tables', *third_party.table_inputs(ROOT, BUILD / 'downloads'))
    if every or a.step == 'compile':
        compile_all(where, a.jobs)
    if every or a.step == 'link':
        return 0 if verify(link(where)) else 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
