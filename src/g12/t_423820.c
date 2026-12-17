/*
 * src/GAME/t_423820.c -- Clean C reconstruction of 0x00423820 (68 B + 12 B align = 80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00423820..0x0042386c (TU 12, GAME region).
 * - Semantics: Initializes a destination word-struct from a source word-struct: sets
 *   field +0x00 to 13, copies source fields +0x00/+0x02/+0x04 to destination
 *   +0x14/+0x16/+0x18, zeroes destination +0x1c/+0x1e/+0x20, sets +0x3e to 10
 *   and +0x2c/+0x2e/+0x30 to 0x80. Two trailing __fastcall stack arguments are
 *   accepted but unused (callee cleans 8 bytes).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct Obj {
    short v00;
    short v02;
    short v04;
    short _pad06[7];
    short v14;
    short v16;
    short v18;
    short _pad1a;
    short v1c;
    short v1e;
    short v20;
    short _pad22[5];
    short v2c;
    short v2e;
    short v30;
    short _pad32[6];
    short v3e;
} Obj;

void __fastcall t_423820(Obj *src, Obj *dst, int unused0, int unused1)
{
    dst->v00 = 0x000d;
    dst->v14 = src->v00;
    dst->v16 = src->v02;
    dst->v18 = src->v04;
    dst->v20 = 0;
    dst->v1e = 0;
    dst->v1c = 0;
    dst->v3e = 0x000a;
    dst->v30 = 0x0080;
    dst->v2e = 0x0080;
    dst->v2c = 0x0080;
}
