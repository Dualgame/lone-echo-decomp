"""Four number tables of the game that are results of a calculation or public data, made again bit for bit.

kF512                 cgfog.cpp: integral 0 .. v of exp(-u tan x) dx, light scattered in air (Sun, Ramamoorthi,
                      Narasimhan, Nayar 2005). [i][j]: u = 2 i / 511, v = pi / 2 * j / 511.
kDiffuseScatterData   cgskin.cpp: light on a ring of skin, integrated in advance (Penner, GPU Pro 2) with the six
                      Gaussians of d'Eon and Luebke (GPU Gems 3, chapter 14).
kStarData             cr14starrenderer.cpp: every star brighter than magnitude 7.0 in the HYG star database, version 3.
PreethamSH            sphericalharmonics.cpp: the Preetham sky in spherical harmonics (Habel, Mustata, Wimmer 2008),
                      the numbers of the header poly_coeffs.h that the authors offer with the paper.

Each result is compared with the SHA-256 of the table in the game.
"""
from __future__ import annotations

import csv
import hashlib
import math
import re
import struct
from pathlib import Path

N = 512
# Gauss-Kronrod pair with 5 and 11 points on [-1, 1]: node, Kronrod weight, Gauss weight (0: node of the longer rule only)
G5 = [(0.0, 128 / 225)] + [(math.sqrt(5 - 2 * s * math.sqrt(10 / 7)) / 3, (322 + 13 * s * math.sqrt(70)) / 900) for s in (1, -1)]


def kronrod5():
    """The pair, calculated: the new nodes are the zeros of the Stieltjes polynomial of P5, the weights integrate every polynomial up to degree 10 exactly."""
    old = [x for x, _ in G5]
    p5 = [0, 15 / 8, 0, -70 / 8, 0, 63 / 8]                     # Legendre polynomial, coefficients of x^k
    moment = lambda k: 0.0 if k % 2 else 2 / (k + 1)  # noqa: E731
    pm = lambda k: sum(c * moment(i + k) for i, c in enumerate(p5))  # noqa: E731
    # E6 = x^6 + a x^4 + b x^2 + c with integral P5 E6 x^k = 0 for k = 1, 3, 5
    a, b, c = solve([[pm(k + 4), pm(k + 2), pm(k)] for k in (1, 3, 5)], [-pm(k + 6) for k in (1, 3, 5)])
    f = lambda y: ((y + a) * y + b) * y + c  # noqa: E731
    new, step = [], 1 / 1000
    for i in range(1000):
        lo, hi = i * step, (i + 1) * step
        if f(lo) * f(hi) < 0:
            for _ in range(200):
                mid = (lo + hi) / 2
                lo, hi = (mid, hi) if f(lo) * f(mid) > 0 else (lo, mid)
            new.append(math.sqrt((lo + hi) / 2))
    nodes = sorted(old + new)                                   # 0 and five positive ones
    w = solve([[(1 if x == 0 else 2) * (x ** k if k else 1.0) for x in nodes] for k in range(0, 12, 2)], [moment(k) for k in range(0, 12, 2)])
    gauss = dict(G5)
    return [(s * x, q, gauss.get(x, 0.0)) for x, q in zip(nodes, w) for s in ((1, -1) if x else (1,))]


def solve(m, v):
    m = [list(r) + [x] for r, x in zip(m, v)]
    n = len(m)
    for i in range(n):
        k = max(range(i, n), key=lambda r: abs(m[r][i]))
        m[i], m[k] = m[k], m[i]
        for r in range(n):
            if r != i:
                q = m[r][i] / m[i][i]
                m[r] = [x - q * y for x, y in zip(m[r], m[i])]
    return [m[i][n] / m[i][i] for i in range(n)]


def text(values):
    """double -> float -> the text of printf %g, as the tables were written."""
    b = struct.pack(f'<{len(values)}f', *values)
    return ['%.6g' % x for x in struct.unpack(f'<{len(values)}f', b)]


def f512():
    """Adaptive: a piece is halved until the two rules agree to tolerance x the first estimate. In a few places
    they agree by chance; those entries are off by up to 1e-5, in the shipped table too."""
    rule, tolerance, exp, tan, out = kronrod5(), 1e-6, math.exp, math.tan, []

    def piece(u, a, b):
        c, h, k, g = (a + b) / 2, (b - a) / 2, 0.0, 0.0
        for x, wk, wg in rule:
            y = exp(-u * tan(c + h * x))
            k += wk * y
            g += wg * y
        return k * h, abs(k - g) * h

    for i in range(N):
        u = i * 2 / (N - 1)
        for j in range(N):
            todo, total, limit = [(0.0, j * (math.pi / 2) / (N - 1))], 0.0, None
            while todo:
                a, b = todo.pop()
                k, d = piece(u, a, b)
                if limit is None:
                    limit = tolerance * abs(k)
                if d <= limit:
                    total += k
                else:
                    todo += [((a + b) / 2, b), (a, (a + b) / 2)]
            out.append(total)
    return text(out)


# variance (mm^2) and weights of red, green, blue: GPU Gems 3, chapter 14. The game has 0.0001 where the book has 0 in the last row
SKIN = [(0.0064, (0.233, 0.455, 0.649)), (0.0484, (0.100, 0.336, 0.344)), (0.187, (0.118, 0.198, 0.0)), (0.567, (0.113, 0.007, 0.007)), (1.99, (0.358, 0.004, 0.0)), (7.41, (0.078, 0.0001, 0.0001))]


def diffuse_scatter():
    step = struct.unpack('<f', struct.pack('<f', 0.05))[0]      # a float in a calculation with doubles
    angles, a = [], -math.pi
    while a <= math.pi:
        angles.append(a)
        a += step
    light = []                                                  # column -> (sample, light on it), dark samples left out
    for j in range(N):
        theta = math.acos(j / N * 2 - 1)
        light.append([(k, c) for k, c in ((k, min(max(math.cos(theta + x), 0.0), 1.0)) for k, x in enumerate(angles)) if c])
    out = []
    for i in range(N):
        radius = 1 / (0.001 + (2.5 - 0.001) * (i / N))
        weights = [[0.0] * len(angles) for _ in range(3)]
        for k, x in enumerate(angles):
            d = abs(2 * radius * math.sin(x * 0.5))
            for v, rgb in SKIN:
                v *= 1.414
                g = 1 / math.sqrt(2 * math.pi * v) * math.exp(-(d * d) / (2 * v))
                for c in range(3):
                    weights[c][k] += g * rgb[c]
        sums = []
        for w in weights:
            s = 0.0
            for x in w:
                s += x
            sums.append(s)
        for lit in light:
            for w, s in zip(weights, sums):
                t = 0.0
                for k, c in lit:
                    t += c * w[k]
                out.append(t / s)
            out.append(1.0)
    return text(out)


SUN_COLOUR = 0.656                                              # B-V of the sun, also taken for a star without a colour index
FAINT, BRIGHT = 6.99, -1.44                                     # magnitudes of size 0 and size 1 (Sirius)


def star_colour(bv):
    """B-V -> temperature (Ballesteros 2012) -> red, green, blue by the curves of Tanner Helland, 255 = 1. They are not limited to 1 at the top: red reaches 1.018."""
    t = 4600 * (1 / (0.92 * bv + 1.7) + 1 / (0.92 * bv + 0.62)) / 100
    red = 255 if t <= 66 else 329.698727446 * (t - 60) ** -0.1332047592
    green = 99.4708025861 * math.log(t) - 161.1195681661 if t <= 66 else 288.1221695283 * (t - 60) ** -0.0755148492
    blue = 255 if t >= 66 else 0 if t <= 19 else 138.5177312231 * math.log(t - 10) - 305.0447927307
    return red / 255, green / 255, blue / 255


def star_size(magnitude):
    return (FAINT - magnitude) / (FAINT - BRIGHT)


def star_data(path):
    """Direction from the columns x y z of the database (y and z change places: north is up)."""
    out = []
    with open(path, newline='', encoding='utf-8') as f:
        for row in csv.DictReader(f):
            magnitude = float(row['mag'])
            if not BRIGHT <= magnitude <= FAINT:                # the sun is the first row
                continue
            x, y, z = (float(row[k]) for k in 'xyz')
            n = math.sqrt(x * x + y * y + z * z)
            out += ['%.6f' % v for v in (x / n, z / n, y / n, *star_colour(float(row['ci'] or SUN_COLOUR)), star_size(magnitude))]
    return out


def preetham_sh(path):
    """The seven tables of poly_coeffs.h, one behind the other."""
    source = re.sub(r'//[^\n]*', '', Path(path).read_text(encoding='latin-1'))
    tables = re.findall(r'double PreethamSHband(\d)((?:\[\d+\])+)\s*=\s*(\{.*?\});', source, re.S)
    out = []
    for band, (name, size, body) in enumerate(tables):
        numbers = re.findall(r'[-+]?\d+(?:\.\d*)?(?:e[-+]?\d+)?', body)
        if int(name) != band or len(numbers) != math.prod(map(int, re.findall(r'\d+', size))):
            raise ValueError(f'{path}: PreethamSHband{name}')
        out += numbers
    return out


TABLES = {     # name: (maker, type, option with its input file, SHA-256 of the shipped bytes)
    'kF512': (f512, 'f', None, '9b93e441334273aa54a9123018fb53e1db483de815a68101d9f77c38a838b4a8'),
    'kDiffuseScatterData': (diffuse_scatter, 'f', None, '14fbca6023f1002121c658d7c2d7d8e93ce81ee83f0c067d426fde415932d4c2'),
    'kStarData': (star_data, 'f', 'hyg', '761e9a96ce1c6fd56b704d51438194d5c9ab3fc1b440f9c668ac73ff7a1553ab'),
    'PreethamSH': (preetham_sh, 'd', 'sh', '223032c3128297bd06d796b32bf3fd11ee7104fd583957a93a0b94a0b246e323'),
}


def pack(words, kind='f'):
    return struct.pack(f'<{len(words)}{kind}', *map(float, words))


def literal(word, kind='f'):
    word += '' if '.' in word or 'e' in word else '.0'
    return word + ('f' if kind == 'f' else '')


def make(out: Path, stars: Path, sky: Path) -> None:
    out.mkdir(parents=True, exist_ok=True)
    note = out / 'done.txt'
    want = '\n'.join(t[3] for t in TABLES.values())
    if note.exists() and note.read_text() == want:
        print('number tables: there already')
        return
    for name, (maker, kind, option, digest) in TABLES.items():
        words = maker({'hyg': stars, 'sh': sky}[option]) if option else maker()
        if hashlib.sha256(pack(words, kind)).hexdigest() != digest:
            raise SystemExit(f'{name} differs from the table in the game. Delete build/downloads and try again.')
        if name == 'PreethamSH':                             # the source includes the header of the authors as it is
            (out / 'poly_coeffs.h').write_bytes(sky.read_bytes())
        else:
            (out / f'{name}.inc').write_text(''.join('    ' + ', '.join(literal(w, kind) for w in words[i:i + 8]) + ',\n' for i in range(0, len(words), 8)))
    note.write_text(want)
    print(f'number tables: {len(TABLES)} made, all equal to those in the game')
