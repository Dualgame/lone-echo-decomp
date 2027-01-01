"""The two steps after the link: the hashes of names, and the stamps no source can give."""
from __future__ import annotations

import struct
import uuid

# RAD_SYM("name") compiles to `RaDsSyMbOlPrEfIxname`; the game's build wrote the hash of the name over the first
# 8 bytes after the link. RAD_SOUND_SYM("name") has `RaDsNdSyMbLpReFxname` and a hash of 4 bytes.
SYMBOL, SOUND = b'RaDsSyMbOlPrEfIx', b'RaDsNdSyMbLpReFx'
_POLY, _M = 0x95AC9329AC4BC9B5, (1 << 64) - 1
_seeds = None


def symbol64(name: bytes) -> int:
    """CSymbol64 of a name: CRC-64, polynomial 0x95AC9329AC4BC9B5, of the lower-case name."""
    global _seeds
    if _seeds is None:
        _seeds = []
        for i in range(256):
            v = 0x2B5926535897936A if i & 0x80 else 0
            if i & 0x40:
                v ^= _POLY
            sh = 0x20
            while sh:
                v = (2 * v) & _M
                if i & sh:
                    v ^= _POLY
                sh >>= 1
            _seeds.append((2 * v) & _M)
    r = _M
    for ch in name:
        if 0x41 <= ch <= 0x5A:
            ch += 32
        r = (((r << 8) & _M) ^ _seeds[(r >> 56) & 0xFF] ^ ch) & _M
    return r


def sound32(name: bytes) -> int:
    """CSoundSymbol of a name = its Wwise id: FNV-1, 32 bit, of the lower-case name."""
    r = 2166136261
    for ch in name.lower():
        r = ((r * 16777619) & 0xFFFFFFFF) ^ ch
    return r


def fill_hashes(image: bytes) -> tuple[bytes, int]:
    out, count = bytearray(image), 0
    for literal, size, value in ((SYMBOL, 8, lambda n: struct.pack('<Q', symbol64(n))), (SOUND, 4, lambda n: struct.pack('<I', sound32(n)))):
        tag = literal[size:]
        at = image.find(tag)
        while at >= 0:
            end = image.index(b'\0', at)
            if image[at - size:at] not in (bytes(size), literal[:size]):
                raise ValueError(f'the place for the hash at {at - size:#x} is not empty')
            out[at - size:at] = value(image[at + len(tag):end])
            count += 1
            at = image.find(tag, end)
    return bytes(out), count


def stamp(image: bytes, target: dict) -> tuple[bytes, int]:
    """Write the link time, the time of the export table and the identity of the PDB: 36 bytes.

    Everything else in those records has to be right already, or this stops."""
    u = struct.unpack_from
    pe = u('<I', image, 0x3c)[0]
    sections = [u('<4I', image, pe + 24 + u('<H', image, pe + 20)[0] + 40 * i + 8) for i in range(u('<H', image, pe + 6)[0])]

    def offset(rva):
        return next(raw + rva - va for _, va, size, raw in sections if va <= rva < va + size)
    (exports, _), (debug, size) = u('<2I', image, pe + 24 + 112), u('<2I', image, pe + 24 + 112 + 48)
    link_time, export_time = (struct.pack('<I', int(target[k], 16)) for k in ('link_time', 'export_time'))
    places, records, same = [(pe + 8, link_time), (offset(exports) + 4, export_time)], [], {}
    for at in range(offset(debug), offset(debug) + size, 28):
        kind, length, _, raw = u('<4I', image, at + 12)
        places.append((at + 4, link_time))
        records.append([kind, length])
        if kind == 2:
            places.append((raw + 4, uuid.UUID(target['pdb_guid']).bytes_le))
            same = {'pdb age': u('<I', image, raw + 20)[0], 'pdb path': image[raw + 24:raw + length].split(b'\0')[0].decode('latin-1')}
    same['debug records'] = records
    if same != target['same']:
        raise SystemExit(f'not stamped, the debug records differ: {same}')
    out = bytearray(image)
    for at, value in places:
        out[at:at + len(value)] = value
    return bytes(out), sum(len(v) for _, v in places)
