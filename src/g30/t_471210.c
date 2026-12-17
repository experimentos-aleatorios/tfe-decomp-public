/*
 * probes/r_471210/READABLE.c -- Clean C reconstruction of 0x00471210 (26 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471210..0x00471230 (TU 30, GAME).
 * - Semantics: __fastcall setter taking (ecx=this, edx=a1, stack a2,a3,a4) and
 *   storing four 32-bit fields at offsets 0,4,8,12 of *this. Returns via ret 0xC
 *   (3 stack args).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 26 B code, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Vec4i {
    int x;
    int y;
    int z;
    int w;
} Vec4i;

void __fastcall t_471210(Vec4i *this, int a1, int a2, int a3, int a4)
{
    this->x = a1;
    this->y = a2;
    this->z = a3;
    this->w = a4;
}
