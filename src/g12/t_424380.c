/*
 * src/game/t_424380.c -- Clean C reconstruction of 0x00424380 (34 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00424380..0x004243a8 (TU 12, GAME). Leaf function.
 * - Semantics: Initializes a record pointed to by `dst` (ecx? actually edx) from `src`:
 *   sets dst->type = 0x1b, copies src->f0/src->f4 into dst->f14/f18, stores a 16-bit
 *   value (4th arg) into dst->f4, and clears dst->f3e. First stack argument is unused.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct Src {
    int f0;
    int f4;
} Src;

typedef struct Dst {
    short f0;
    char pad02[2];
    short f4;
    char pad06[14];
    int f14;
    int f18;
    char pad1c[34];
    short f3e;
} Dst;

void __fastcall t_424380(Src *src, Dst *dst, int unused, unsigned short value)
{
    dst->f0 = 0x1b;
    dst->f14 = src->f0;
    dst->f18 = src->f4;
    dst->f4 = value;
    dst->f3e = 0;
}
