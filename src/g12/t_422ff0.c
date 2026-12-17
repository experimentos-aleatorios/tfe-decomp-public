/*
 * src/g12/t_422ff0.c -- Clean C reconstruction of 0x00422ff0 (80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422ff0..0x00423040 (TU 12, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Src_422ff0 {
    unsigned short w0;
    unsigned short w2;
    unsigned short w4;
    unsigned short w6;
} Src_422ff0;

typedef struct Dst_422ff0 {
    unsigned short type;
    unsigned char _pad02[14];
    int val10;
    unsigned short val14;
    unsigned short val16;
    unsigned short val18;
    unsigned char _pad1a[30];
    unsigned short val38;
    unsigned char _pad3a[6];
    int val40;
    int val44;
} Dst_422ff0;

extern int g_00a319f4;

void __fastcall t_422ff0(Src_422ff0 *src, Dst_422ff0 *dst, int arg)
{
    dst->val10 = g_00a319f4;
    if (g_00a319f4 != 0) {
        dst->type = 3;
        dst->val14 = src->w0;
        dst->val16 = src->w2;
        dst->val18 = src->w4;
        dst->val38 = src->w6;
        dst->val44 = arg;
        dst->val40 = 0;
    }
}
