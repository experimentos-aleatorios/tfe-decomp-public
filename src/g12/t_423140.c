/*
 * src/g12/t_423140.c -- Clean C reconstruction of 0x00423140 (96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00423140..0x004231a0 (TU 12, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

/*
 * probes/r_423140/cand.c
 */

typedef struct Src423140 {
    unsigned short w0;
    unsigned short w2;
    unsigned short w4;
} Src423140;

typedef struct Dst423140 {
    unsigned short code;            /* 0x00 */
    unsigned char pad02[14];         /* 0x02..0x0f */
    int gval;                       /* 0x10 */
    unsigned short w14;             /* 0x14 */
    unsigned short w16;             /* 0x16 */
    unsigned short w18;             /* 0x18 */
    unsigned char pad1a[18];        /* 0x1a..0x2b */
    unsigned short w2c;             /* 0x2c */
    unsigned short w2e;             /* 0x2e */
    unsigned short w30;             /* 0x30 */
    unsigned char pad32[6];          /* 0x32..0x37 */
    unsigned short w38;             /* 0x38 */
    unsigned char pad3a[6];         /* 0x3a..0x3f */
    int zero;                       /* 0x40 */
    int arg3;                       /* 0x44 */
} Dst423140;

extern int g_00a319b0;
extern void __fastcall fn_41ae10(int);

void __fastcall t_423140(Src423140 *src, Dst423140 *dst, int third)
{
    dst->gval = g_00a319b0;
    if (g_00a319b0 != 0) {
        dst->code = 0x25;
        dst->w14 = src->w0;
        dst->w16 = src->w2;
        dst->w18 = src->w4;
        dst->w30 = 0x100;
        dst->w2e = 0x100;
        dst->w2c = 0x100;
        dst->arg3 = third;
        dst->zero = 0;
        dst->w38 = 0x80;
        fn_41ae10(0);
    }
}