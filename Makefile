# Top-level Makefile for The Fifth Element (PC, 1998) matching decompilation.
#
# Usage:
#   make inventory
#   PC_EXE=/path/to/PC.EXE make check
#   SDK_DIR=/path/to/sdk UNIT=src/g00/t_401000.c make compile
#   SDK_DIR=/path/to/sdk make compile-all
#   make clean

SHELL := /bin/bash
PC_SHA256 := d2ce5e9b08382a649c1eba17bc684efbcf93657ae0f8cc1d1f685914985c61dd

.PHONY: help inventory check compile compile-all clean

help:
	@echo "Targets:"
	@echo "  make inventory                              - count units, bytes, and .text span coverage"
	@echo "  PC_EXE=/path/to/PC.EXE make check           - verify original PC.EXE SHA-256"
	@echo "  SDK_DIR=/path/to/sdk UNIT=... make compile  - compile one unit with MSVC 5.0 SP3"
	@echo "  SDK_DIR=/path/to/sdk make compile-all       - compile all units listed in build/units.tsv"
	@echo "  make clean                                  - remove build/out/"

inventory:
	@python3 -c 'import pathlib; rows=[l.split("\t") for l in pathlib.Path("build/units.tsv").read_text().splitlines() if l and not l.startswith("#")]; span=sum(int(r[1],16)-int(r[0],16) for r in rows); src_b=sum(pathlib.Path(r[2]).stat().st_size for r in rows); groups=len({pathlib.Path(r[2]).parent.name for r in rows}); print(f"source units:  {len(rows)}\nsource groups: {groups}\nsource bytes:  {src_b:,}\n.text spans:   {span:,} / 692,053 B ({100.0*span/692053:.1f}%)")'

check:
	@if [ -z "$(PC_EXE)" ] || [ ! -f "$(PC_EXE)" ]; then \
		echo "error: set PC_EXE=/path/to/PC.EXE" >&2; exit 2; \
	fi
	@printf '%s  %s\n' "$(PC_SHA256)" "$(PC_EXE)" | sha256sum -c -

compile:
	@if [ -z "$(UNIT)" ]; then \
		echo "error: set UNIT=src/gXX/t_....c" >&2; exit 2; \
	fi
	@bash build/compile.sh "$(UNIT)"

compile-all:
	@bash build/compile.sh --all

clean:
	rm -rf build/out
