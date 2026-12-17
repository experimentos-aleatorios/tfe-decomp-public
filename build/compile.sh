#!/usr/bin/env bash
# Compile one or all recovered units from build/units.tsv using MSVC 5.0 SP3
# (CL.EXE 11.00.7022) under wibo.
#
# Usage:
#   SDK_DIR=/path/to/sdk bash build/compile.sh src/g00/t_401000.c
#   SDK_DIR=/path/to/sdk bash build/compile.sh --all
set -euo pipefail

REPO="$(cd "$(dirname "$0")/.." && pwd)"
OUT="${OUT:-$REPO/build/out}"
TSV="$REPO/build/units.tsv"

if [ -z "${SDK_DIR:-}" ]; then
    echo "error: set SDK_DIR=/path/to/sdk (containing msvc5sp3/, dx5sdk/, and wibo/)" >&2
    exit 2
fi

SDK_ABS="$(cd "$SDK_DIR" && pwd)"
WIBO="${WIBO:-$SDK_ABS/wibo/wibo}"
VC_ROOT="${VC_ROOT:-$SDK_ABS/msvc5sp3/DEVSTUDIO/VC}"
CL_EXE="$VC_ROOT/BIN/CL.EXE"
SHARED_BIN="$SDK_ABS/msvc5sp3/DEVSTUDIO/SHAREDIDE/BIN"

# DirectX 5 SDK layout may use sdk/inc or include
DX5_INC="$SDK_ABS/dx5sdk/sdk/inc"
[ -d "$DX5_INC" ] || DX5_INC="$SDK_ABS/dx5sdk/include"
DX5_LIB="$SDK_ABS/dx5sdk/sdk/lib"
[ -d "$DX5_LIB" ] || DX5_LIB="$SDK_ABS/dx5sdk/lib"

for req in "$WIBO" "$CL_EXE"; do
    if [ ! -f "$req" ]; then
        echo "error: missing required toolchain binary: $req" >&2
        exit 2
    fi
done

mkdir -p "$OUT/obj" "$OUT/tmp"

to_win() {
    printf 'Z:%s' "${1//\//\\}"
}

WIN_BINS="$(to_win "$VC_ROOT/BIN");$(to_win "$SHARED_BIN")"
export WIBO_PATH="$WIN_BINS"
export INCLUDE="$(to_win "$DX5_INC");$(to_win "$VC_ROOT/INCLUDE")"
export LIB="$(to_win "$DX5_LIB");$(to_win "$VC_ROOT/LIB")"
export TMP="$(to_win "$OUT/tmp")"
export TEMP="$(to_win "$OUT/tmp")"

cd "$REPO"

compile_one() {
    local rel="$1"
    local flags="$2"
    local obj="$OUT/obj/${rel#src/}"
    obj="${obj%.c}.obj"
    mkdir -p "$(dirname "$obj")"
    local win_src="${rel//\//\\}"
    local win_obj="$(to_win "$obj")"
    # shellcheck disable=SC2086
    PATH="$WIN_BINS;$PATH" "$WIBO" "$CL_EXE" $flags "/Fo$win_obj" "$win_src"
}

if [ "${1:-}" = "--all" ]; then
    count=0
    while IFS=$'\t' read -r _lo _hi rel flags; do
        [[ -z "$rel" || "$rel" == \#* ]] && continue
        compile_one "$rel" "$flags"
        count=$((count + 1))
    done < "$TSV"
    echo "Compiled $count units into $OUT/obj"
elif [ -n "${1:-}" ]; then
    target="$1"
    line="$(awk -F'\t' -v t="$target" '$3 == t { print $3 "\t" $4; exit }' "$TSV")"
    if [ -z "$line" ]; then
        echo "error: $target not found in build/units.tsv" >&2
        exit 2
    fi
    rel="${line%%$'\t'*}"
    flags="${line#*$'\t'}"
    compile_one "$rel" "$flags"
    echo "OK: $rel"
else
    echo "Usage: SDK_DIR=/path/to/sdk $0 <src/gXX/t_....c | --all>" >&2
    exit 2
fi
