# Notice

This is an unofficial project. It is not made, approved or supported by Ready At Dawn, Meta or any other company
named here. All names and trademarks belong to their owners.

## src/ and config/

`src/` is source code written again from the shipped program of the game Lone Echo. The game, its design, its texts and
its name belong to their owners. **No licence is given for `src/` and `config/`**: they are published for study,
preservation and interoperability, and nothing here allows you to distribute the game or a program built from it.

What was read from the shipped program:

- constants, strings and small tables that stand in `src/` (about 57 KB in eleven tables, and many single values)
- the order lists in `config/link/` (partly from debug symbols of an earlier release)
- 36 bytes of link times and PDB identity, two names for the link, and the SHA-256, all in `config/`

No machine code of the game is in this repository, and no asset.

## patches/

`python tools/build.py fetch` downloads the originals and their licences (`third_party/licenses/`) and applies the files
in `patches/`. A patch says which parts of the original to copy and holds only the text that is new. Each falls under the
licence of its library. **TetGen is free for private, research and educational use only**; commercial use needs the
permission of its author.

| library | version | used for |
|---|---|---|
| zlib | 1.2.11 | library |
| Dear ImGui | 1.49, changed | library and headers |
| jansson | 76760011, changed; headers of 2.9 | library and headers |
| DirectXTex | February 2016 | library and two loaders |
| Elephant Memory Manager | commit b33a029c, changed back to 1.7.3 | library and headers |
| Embree | 1.1.0, changed back to 1.0 | part of the source tree |
| TetGen | 1.4.3, changed | part of the source tree |
| LZ4 | 1.7.5 | part of the source tree |

Public data, downloaded as well: the HYG star database, version 3 (stars), and the coefficients that Habel, Mustata and
Wimmer offer with "Efficient Spherical Harmonics Lighting with the Preetham Skylight Model" (2008).

## Not in this repository

The Microsoft compiler and Windows SDKs, Wwise, LibOVR and NVAPI belong to their owners. You need your own copies under
their licences. AMD AGS, BugSplat and Oodle are DLLs of the game; `config/link/implibs.json` holds the names of the 22
functions the program calls. See README.md, "What you need".
