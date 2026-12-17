/*
 * probes/r_44f6c0/READABLE.c -- Clean C reconstruction of 0x0044f6c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044f6c0..0x0044f734 (TU 26, 116 B code / 128 B span).
 * - Semantics: Clears a 0x188-byte global DWORD buffer at 0x00a5c660 (0x62 dwords)
 *   and initializes fields of a caller-provided struct (fastcall, this in ecx).
 *   Sets several shorts to 0, f_04=0xfa, counters f_130/f_134 to 5/2, and
 *   coordinate/size-like ints to 0x2d5/0xb4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct S_44f6c0 {
    short f_00;
    short f_02;
    short f_04;
    short f_06;
    short f_08;
    short f_0a;
    short f_0c;
    char  pad_0e[0x102];
    int   f_110;
    int   f_114;
    int   f_118;
    int   f_11c;
    int   f_120;
    int   f_124;
    int   f_128;
    int   pad_12c;
    int   f_130;
    int   f_134;
} S_44f6c0;

extern int g_00a5c660[0x62];

void __fastcall t_44f6c0(S_44f6c0 *p)
{
    int i;
    for (i = 0; i < 0x62; i++) {
        g_00a5c660[i] = 0;
    }

    p->f_00 = 0;
    p->f_02 = 0;
    p->f_08 = 0;
    p->f_0a = 0;
    p->f_0c = 0;
    p->f_110 = 0;
    p->f_114 = 0;

    p->f_04 = 0xfa;
    p->f_130 = 5;
    p->f_134 = 2;
    p->f_11c = 0x2d5;
    p->f_118 = 0x2d5;
    p->f_124 = 0xb4;
    p->f_120 = 0xb4;
    p->f_128 = 0x2d5;
}
