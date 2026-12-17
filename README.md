# The Fifth Element (PC, 1998) Decompilation

Work-in-progress matching C/C++ decompilation of *The Fifth Element* (PC, 1998, Kalisto Entertainment).

The target binary is `PC.EXE` from the original PC release: Win32 PE32, **808,960 bytes**, SHA-256 `d2ce5e9b08382a649c1eba17bc684efbcf93657ae0f8cc1d1f685914985c61dd` (see [The_Fifth_Element.nrg.sha256](The_Fifth_Element.nrg.sha256) for the original disc image hash).

> **Status:** Decompilation is **in progress** (not yet a standalone full-image source-only rebuild). `src/` currently contains **1,693 recovered C/C++ units** covering **482,432 bytes of the 692,053-byte `.text` section (69.7%)**, each verified to compile byte-identically under MSVC 5.0 SP3. Remaining functions, full source-only linking, live CRT matching, and type/header cleanup remain open.

> **Copyright notice:** This repository contains decompiled source code and build manifests only. No original game executables, disc images, game assets, or proprietary Microsoft/DirectX SDK files are included.

## Repository Layout

- `src/g00/` … `src/gXX/` — Recovered C/C++ source units (`t_<va>.c`), grouped by translation unit.
- `build/units.tsv` — Per-unit VA range (`va_start`, `va_end`), source path, and exact MSVC 5.0 SP3 `CL.EXE` flags for all 1,693 units.
- `build/compile.sh` — Helper to compile individual units or all registered units using a local MSVC 5.0 SP3 + DirectX 5 SDK + `wibo` installation.
- `The_Fifth_Element.nrg.sha256` — SHA-256 checksum of the original PC disc image.
- `Makefile` — Inventory, target-hash check, and compile targets.

## Target Toolchain

Original binary evidence pins the build environment to:

- **Compiler:** Microsoft Visual C++ 5.0 SP3 (`CL.EXE` 11.00.7022)
- **Linker / Resource tools:** `LINK.EXE` 5.10.7303, `CVTRES.EXE` 5.00.1668.1
- **SDK:** DirectX 5 SDK (`ddraw.h`, `dsound.h`, `dinput.h`, `d3d.h`)
- **Linux runner:** `wibo` 1.2.0 (or Wine / Windows)

## Usage

```sh
# Print source unit count, byte count, and .text coverage
make inventory

# Verify your original PC.EXE copy
PC_EXE=/path/to/PC.EXE make check

# Compile a single recovered unit with its exact MSVC 5.0 SP3 flags
SDK_DIR=/path/to/sdk UNIT=src/g00/t_401000.c make compile

# Compile all 1,693 recovered units into build/out/obj/
SDK_DIR=/path/to/sdk make compile-all

# Clean build outputs
make clean
```

`SDK_DIR` should contain `msvc5sp3/DEVSTUDIO/VC/{BIN,INCLUDE,LIB}`, `dx5sdk/{include,lib}`, and `wibo/wibo` (or override `WIBO` / `VC_ROOT` in the environment).
