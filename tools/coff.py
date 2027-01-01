"""COFF objects and static libraries: reading, and the small edits the link needs.

None of these edits changes a byte of code or data. They set section order, COMDAT checksums,
symbol table entries and relocation targets, which is how the link order in config/link/ is applied.
"""
from __future__ import annotations

import collections
import re
import struct


def symbols(b: bytes) -> dict:
    """{index: (name, section, storage class)} of a COFF object, plain or /bigobj"""
    big = b[:4] == b'\0\0\xff\xff'
    symptr, nsym = struct.unpack_from('<II', b, 48 if big else 8)
    size, fmt = (20, '<IiHBB') if big else (18, '<IhHBB')
    strings, out, i = symptr + size * nsym, {}, 0
    while i < nsym:
        o = symptr + size * i
        raw, (_, section, _, kind, naux) = b[o:o + 8], struct.unpack_from(fmt, b, o + 8)
        if raw[:4] == b'\0\0\0\0':
            at = strings + struct.unpack_from('<I', raw, 4)[0]
            raw = b[at:b.index(b'\0', at)]
        out[i] = raw.rstrip(b'\0').decode('latin-1'), section, kind
        i += 1 + naux
    return out


def put_first(b: bytes, want: dict) -> bytes:
    """Zero the checksum of the COMDAT sections in `want` {section number: expected checksum}.

    link.exe sorts such a section in front of its equals, so this copy is the one it keeps when it
    folds identical functions. No section contents change."""
    big = b[:4] == b'\0\0\xff\xff'
    symptr, nsym = struct.unpack_from('<II', b, 48 if big else 8)
    size, fmt = (20, '<IiHBB') if big else (18, '<IhHBB')
    out, left, i = bytearray(b), dict(want), 0
    while i < nsym:
        o = symptr + size * i
        value, sec, _, sc, naux = struct.unpack_from(fmt, b, o + 8)
        if sc == 3 and naux and value == 0 and sec in left:
            if struct.unpack_from('<I', b, o + size + 8)[0] != left.pop(sec):
                raise ValueError(f'section {sec} has another checksum')
            out[o + size + 8:o + size + 12] = bytes(4)
        i += 1 + naux
    if left:
        raise ValueError(f'no section {sorted(left)[:3]}')
    return bytes(out)


def put_order(b: bytes, moves: dict) -> bytes:
    """Renumber sections of an object. moves = {number: (number whose place it takes, name, size)}.

    link.exe lays out sections of one name by section number and needs an associated COMDAT section
    behind its parent, so all sections get new numbers that respect both. Only headers and section
    numbers in symbols move; contents, relocations and symbol indexes stay."""
    big = b[:4] == b'\0\0\xff\xff'
    symptr, nsym = struct.unpack_from('<II', b, 48 if big else 8)
    count = struct.unpack_from('<I', b, 44)[0] if big else struct.unpack_from('<H', b, 2)[0]
    start, size, fmt = (56, 20, '<i') if big else (20 + struct.unpack_from('<H', b, 16)[0], 18, '<h')
    if set(moves) != {n for n, *_ in moves.values()}:
        raise ValueError('not a permutation')
    heads = {i: b[start + 40 * (i - 1):start + 40 * i] for i in range(1, count + 1)}
    name = {i: h[:8] for i, h in heads.items()}
    turn = {i: i for i in heads}
    for i, (n, group, length) in moves.items():
        if i not in heads or name[i].rstrip(b'\0') != group.encode() or name[n] != name[i] or struct.unpack_from('<I', heads[i], 16)[0] != length:
            raise ValueError(f'section {i} is not {group} of {length} B, or a move between two names')
        turn[i] = n
    leans, aux, k = {}, {}, 0
    while k < nsym:
        o = symptr + size * k
        sec, naux = struct.unpack_from(fmt, b, o + 12)[0], b[o + size - 1]
        if b[o + size - 2] == 3 and sec > 0 and naux and b[o + size + 14] == 5:
            a = o + size
            aux[a] = leans[sec] = struct.unpack_from('<H', b, a + 12)[0] | (struct.unpack_from('<H', b, a + 16)[0] << 16 if big else 0)
        k += 1 + naux
    family = collections.defaultdict(list)
    for i in sorted(leans):
        family[leans[i]].append(i)
    free = {i for i in heads if name[i].startswith((b'.pdata', b'.debug')) and i in leans}
    rows = collections.defaultdict(list)
    for i in sorted(heads.keys() - free, key=turn.get):
        rows[name[i]].append(i)
    new, order = {}, sorted(rows, key=lambda n: not n.startswith(b'.text'))

    def number(i):
        new[i] = len(new) + 1
        if i in leans:
            family[leans[i]].remove(i)
        for f in (family[i], family[leans[i]] if i in leans else []):
            while f and f[0] in free:
                number(f[0])

    def one(strict):
        done = False
        for n in order:
            while rows[n] and (rows[n][0] not in leans or leans[rows[n][0]] in new and (not strict or family[leans[rows[n][0]]][0] == rows[n][0])):
                number(rows[n].pop(0))
                done = True
                if not strict:
                    return True
        return done
    while len(new) < count:
        if not one(True) and not one(False):
            raise ValueError('the wanted order puts a section in front of the one it leans on')
    out = bytearray(b)
    for i, n in new.items():
        out[start + 40 * (n - 1):start + 40 * n] = heads[i]
    k = 0
    while k < nsym:
        o = symptr + size * k
        sec = struct.unpack_from(fmt, b, o + 12)[0]
        if sec > 0:
            struct.pack_into(fmt, out, o + 12, new[sec])
        k += 1 + b[o + size - 1]
    for a, parent in aux.items():
        struct.pack_into('<H', out, a + 12, new[parent] & 0xffff)
        if big:
            struct.pack_into('<H', out, a + 16, new[parent] >> 16)
    return bytes(out)


def by_checksum(b: bytes, moves: dict, checksums: dict) -> dict:
    """The same moves for an object in which the sections of `checksums` {number: checksum} have swapped places.

    cl sorts some functions by a hash of their names, and the name of an unnamed namespace holds the name of
    the computer and the path. The checksum of the contents says which section is meant."""
    big = b[:4] == b'\0\0\xff\xff'
    symptr, nsym = struct.unpack_from('<II', b, 48 if big else 8)
    size, fmt = (20, '<IiHBB') if big else (18, '<IhHBB')
    found, i = {}, 0
    while i < nsym:
        o = symptr + size * i
        value, sec, _, sc, naux = struct.unpack_from(fmt, b, o + 8)
        if sc == 3 and naux and value == 0 and sec in checksums:
            found[struct.unpack_from('<I', b, o + size + 8)[0]] = sec
        i += 1 + naux
    if set(found) != set(checksums.values()):
        raise ValueError('a section has another checksum')
    return {found[checksums[n]] if n in checksums else n: move for n, move in moves.items()}


def defined_names(b: bytes) -> list:
    """External names an object defines."""
    return [name for name, section, kind in symbols(b).values() if kind == 2 and section > 0]


def add_names(b: bytes, names: list) -> bytes:
    """Append `names` as undefined external symbols. link.exe resolves them in this order."""
    big = b[:4] == b'\0\0\xff\xff'
    at = 48 if big else 8
    symptr, nsym = struct.unpack_from('<II', b, at)
    end = symptr + (20 if big else 18) * nsym
    strings = b[end:end + struct.unpack_from('<I', b, end)[0]]
    if end + len(strings) != len(b):
        raise ValueError('something stands behind the string table')
    new, text = b'', bytearray(strings)
    for n in names:
        new += struct.pack('<II', 0, len(text)) + struct.pack('<IiHBB' if big else '<IhHBB', 0, 0, 0, 2, 0)
        text += n.encode() + b'\0'
    struct.pack_into('<I', text, 0, len(text))
    out = bytearray(b[:end] + new + text)
    struct.pack_into('<I', out, at + 4, nsym + len(names))
    return bytes(out)


def add_mark(b: bytes, name: str) -> bytes:
    """Append one absolute external symbol, by which the load chain asks for this object."""
    out = bytearray(add_names(b, [name]))
    big = b[:4] == b'\0\0\xff\xff'
    size = 20 if big else 18
    symptr, nsym = struct.unpack_from('<II', out, 48 if big else 8)
    struct.pack_into('<i' if big else '<h', out, symptr + size * (nsym - 1) + 12, -1)
    return bytes(out)


def put_tables(b: bytes, same: dict) -> bytes:
    """Redirect references to a virtual table in `same` {name: equal table that stays}.

    Equal read-only tables all have checksum 0, so put_first cannot choose between them. The table
    that loses its last reference is dropped by /OPT:REF."""
    if not any(n.encode() in b for n in same):
        return b
    syms = symbols(b)
    lost = {}
    for i, y in syms.items():
        if y[0] in same:
            to, seen = same[y[0]], {y[0]}
            while to in same and to not in seen:
                seen.add(to)
                to = same[to]
            lost[i] = to
    at = {y[0]: i for i, y in syms.items() if y[2] == 2}
    big = b[:4] == b'\0\0\xff\xff'
    nsym = struct.unpack_from('<I', b, 52 if big else 12)[0]
    count, start = (struct.unpack_from('<I', b, 44)[0], 56) if big else (struct.unpack_from('<H', b, 2)[0], 20 + struct.unpack_from('<H', b, 16)[0])
    new, out, used = {}, bytearray(b), False
    for i in range(count):
        ptr, _, n, _, ch = struct.unpack_from('<IIHHI', b, start + 40 * i + 24)
        if ch & 0x01000000 and n == 0xffff:
            n, ptr = struct.unpack_from('<I', b, ptr)[0] - 1, ptr + 10
        for o in range(ptr + 4, ptr + 4 + 10 * n, 10):
            k = struct.unpack_from('<I', b, o)[0]
            if k in lost:
                to = at.get(lost[k])
                if to is None:
                    to = new.setdefault(lost[k], nsym + len(new))
                struct.pack_into('<I', out, o, to)
                used = True
    return (add_names(bytes(out), list(new)) if new else bytes(out)) if used else b


def entries(b: bytes) -> list:
    """[(name field, contents)] of a library, without its indexes and long-name table."""
    out, at = [], 8
    if b[:8] != b'!<arch>\n':
        raise ValueError('not a library')
    while at + 60 <= len(b):
        size = int(b[at + 48:at + 58])
        if b[at:at + 16].rstrip() not in (b'/', b'//', b'/<HYBRIDMAP>/'):
            out.append((b[at:at + 16].rstrip(), b[at + 60:at + 60 + size]))
        at += 60 + size + (size & 1)
    return out


def library(parts: list) -> bytes:
    """Build a static library from [(member name, contents, [public names])]."""
    longs, heads = b'', []
    for name, _, _ in parts:
        n = name.encode('latin-1') + b'/'
        if len(n) > 16:
            n, longs = b'/%d' % len(longs), longs + name.encode('latin-1') + b'\0'
        heads.append(n)
    index = [(n, i) for i, (_, _, names) in enumerate(parts) for n in names]
    order = sorted(index, key=lambda x: x[0].encode('latin-1'))
    text = lambda rows: b''.join(n.encode('latin-1') + b'\0' for n, _ in rows)
    head = lambda name, size: b'%-16s%-12d%-6s%-6s%-8d%-10d`\n' % (name, 0, b'', b'', 0, size)
    pad = lambda x: x + b'\n' * (len(x) & 1)
    one, two = 4 + 4 * len(index) + len(text(index)), 8 + 4 * len(parts) + 2 * len(order) + len(text(order))
    at, starts = 8 + 60 + one + (one & 1) + 60 + two + (two & 1) + (60 + len(longs) + (len(longs) & 1) if longs else 0), []
    for _, data, _ in parts:
        starts.append(at)
        at += 60 + len(data) + (len(data) & 1)
    out = b'!<arch>\n' + head(b'/', one) + pad(struct.pack('>I', len(index)) + b''.join(struct.pack('>I', starts[i]) for _, i in index) + text(index))
    out += head(b'/', two) + pad(struct.pack('<I', len(parts)) + struct.pack('<%dI' % len(starts), *starts) + struct.pack('<I', len(order)) + b''.join(struct.pack('<H', i + 1) for _, i in order) + text(order))
    if longs:
        out += head(b'//', len(longs)) + pad(longs)
    return out + b''.join(head(h, len(d)) + pad(d) for h, (_, d, _) in zip(heads, parts))


def import_block(b: bytes, names: list, first: bool) -> tuple:
    """The part of an import library that holds the short imports `names` (no __imp_ prefix) and its
    descriptors. Returns (library, [names it does not have])."""
    parts, left = [], set(names)
    for _, data in entries(b):
        if data[:6] == b'\0\0\xff\xff\0\0':
            name, dll = (x.decode('latin-1') for x in data[20:].split(b'\0')[:2])
            if name in left:
                left.discard(name)
                parts.append((dll, data, ['__imp_' + name] + [name] * (data[18] & 3 == 0)))
        elif first:
            parts.append((None, data, defined_names(data)))
    dll = next((n for n, _, _ in parts if n), 'none.dll')
    return library([(n or dll, d, x) for n, d, x in parts]), sorted(left)


def members(b: bytes) -> dict:
    """{member name in lower case: [contents]} of a static library, without import objects."""
    out, names, at = collections.defaultdict(list), b'', 8
    if b[:8] != b'!<arch>\n':
        raise ValueError('not a library')
    while at + 60 <= len(b):
        name, size = b[at:at + 16].rstrip(), int(b[at + 48:at + 58])
        data = b[at + 60:at + 60 + size]
        if name == b'//':
            names = data
        elif name not in (b'/', b'/<HYBRIDMAP>/') and data[:4] != b'\0\0\xff\xff' or data[4:6] == b'\2\0' and name != b'/':
            if name[:1] == b'/' and name[1:].isdigit():
                o = int(name[1:])
                name = names[o:min(k for k in (names.find(b'\0', o), names.find(b'\n', o), len(names)) if k >= 0)]
            out[re.split(r'[\\/]', name.decode('latin-1').rstrip('/'))[-1].lower()].append(data)
        at += 60 + size + (size & 1)
    return dict(out)
