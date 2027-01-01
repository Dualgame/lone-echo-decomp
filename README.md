# Lone Echo: source code that builds the shipped program

C++ source of the PC game **Lone Echo** (Ready At Dawn, 2017), written again from the shipped program. It compiles and
links to the `loneecho.exe` of the final release, **byte for byte**:

```
size     22,336,512 bytes
SHA-256  9e1a0335e8f04ab4c45ded770f145a6b38325f9ecb669874bb58051dbc889013
```

The workflow [`verify`](.github/workflows/verify.yml) proves it: a clean GitHub machine builds everything from this
repository and fails if the SHA-256 differs. Check your own copy with `certutil -hashfile loneecho.exe SHA256`.

| folder | content |
|---|---|
| `src/` | the game and its engine, 2,860 files |
| `config/` | compiler flags, link order, expected hashes |
| `patches/` | our changes to open-source libraries |
| `tools/` | the build, in Python |

There are no game files, SDKs or third-party sources here. To play, you need the game itself.

## What "byte for byte" means

- All machine code comes from the compiler or from the libraries below. None is copied out of the game.
- **Constants and small tables were read from the shipped program**: about 57 KB in eleven tables, and many single values.
  Four large tables (5.8 MB) are calculated or public data; the build makes them.
- **The link uses order lists** read from the shipped program and from debug symbols of an earlier release.
- **36 bytes are stamped after the link**: link times and the identity of the debug symbols. No source can give them.
- **66 function names have no source.** Only code that the linker drops refers to them, so the link points them at `WinMain`.
- Equal bytes do not prove equal text. Local names and the original comments are unknown.

## What you need

- 64-bit Windows 10 (1803 or later) or 11, [Python](https://www.python.org/downloads/) 3.10 or later, and the
  [Visual C++ Redistributable](https://aka.ms/vs/17/release/vc_redist.x64.exe) (x64)
- 4 GB of free space, and internet access for the open-source libraries
- your own copies of these files, in the folder `sdk/` of this repository (or set `LE_SDK` to another folder):

| folder in `sdk/` | content | from |
|---|---|---|
| `msvc-14.0.24215/` | `bin/amd64`, `include`, `lib/amd64` of `VC` | Visual Studio 2015 Update 3 with KB3165756 |
| `msvc-14.0.23506/` | `bin/amd64`, `include` of `VC` | Visual Studio 2015 Update 1 |
| `winsdk-10.0.14393/` | `Include/{ucrt,shared,um,winrt}`, `Lib/{ucrt,um}/x64` | Windows SDK 10.0.14393 |
| `winsdk-8.1/` | `Include/{um,shared,winrt}` | Windows SDK 8.1 |
| `ucrt-10.0.10240/` | `ucrt` (headers) | Windows SDK 10.0.10240 |
| `wwise-2015.1.5/` | `include`; `lib` from `x64_vc140/Release(StaticCRT)/lib` | Wwise 2015.1.5, build 5533 |
| `lib/` | `LibOVR.lib` (x64, Release, VS2015) and `nvapi64.lib` | Oculus SDK 1.12.0, NVAPI R378 |

Leave out the version folder of the Windows SDKs: `Include\10.0.14393.0\um` becomes `Include\um`.
[`config/inputs.sha256`](config/inputs.sha256) lists every file the build reads. Extra files do no harm.

## Build

```
git clone https://github.com/Dualgame/lone-echo-decomp
cd lone-echo-decomp
python tools/build.py
```

This takes about six minutes on eight cores and ends with `MATCH` or `NO MATCH`. The program is `build/loneecho.exe`.

The steps also run one by one:

| step | does |
|---|---|
| `check` | compares your files in `sdk/` with the list |
| `fetch` | downloads and patches the open-source libraries, makes the number tables |
| `compile` | compiles what changed |
| `link` | links, stamps and compares |

If you change the source, the link may stop, because the order lists in `config/link/` describe the unchanged objects.

## GitHub workflows

- `checks` runs for every pull request and needs no secret.
- `verify` runs on `main` only. It reads the compiler and SDKs from a private repository and uploads neither them nor the
  program.

To run `verify` in a fork, put your `sdk/` files into a private repository. Create the environment `verify`, allow only
the branch `main` in it, and add two secrets: `SDK_REPOSITORY` (owner/name) and `SDK_DEPLOY_KEY` (a read-only deploy key).

## Legal

Unofficial, not connected with Ready At Dawn or Meta. The MIT licence covers the tools and documents only, not `src/`,
`config/` and `patches/`. See [NOTICE.md](NOTICE.md).
