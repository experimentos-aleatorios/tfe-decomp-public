/*
 * src/g00/t_423c20.c -- Clean C reconstruction of 0x00423c20 (113 B + 15 B align = 128 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00423c20..0x00423ca0 (TU 12, GAME).
 * - Semantics: Looks up g_00a30b5c[idx]; if nonzero, initializes struct *s fields, then
 *   calls fn_418dd0 three times to derive random-ish values masked into s fields.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct S {
    unsigned short f0;       /* 0x00 */
    unsigned char  pad2[4];  /* 0x02 */
    unsigned short f6;       /* 0x06 */
    unsigned int   f8;       /* 0x08 */
    unsigned int   fc;       /* 0x0c */
    unsigned char  pad10[12];/* 0x10 */
    unsigned short f1c;      /* 0x1c */
    unsigned short f1e;      /* 0x1e */
    unsigned short f20;      /* 0x20 */
    unsigned char  pad22[18];/* 0x22 */
    unsigned short f34;      /* 0x34 */
    unsigned char  pad36[2]; /* 0x36 */
    unsigned short f38;      /* 0x38 */
    unsigned short f3a;      /* 0x3a */
    unsigned short f3c;      /* 0x3c */
    unsigned short f3e;      /* 0x3e */
    unsigned int   f40;      /* 0x40 */
} S; /* sizeof == 0x44 */

extern int g_00a30b5c[];
extern int __fastcall fn_418dd0(void);

void __fastcall t_423c20(int unused0, S *s, int unused2, int idx)
{
    int v = g_00a30b5c[idx];
    if (v != 0) {
        s->f8 = v;
        s->fc = 0;
        s->f0 = 0x12;
        s->f1c = 0;
        {
            int r = fn_418dd0() & 0xfff;
            s->f20 = 0;
            s->f1e = (unsigned short)r;
        }
        {
            int r = fn_418dd0();
            s->f40 = 0;
            s->f34 = (unsigned short)((r & 0x7ff) + s->f1e);
        }
        {
            int r = fn_418dd0() & 0x7;
            s->f6 = 6;
            r += 7;
            s->f3a = 0;
            s->f3c = (unsigned short)r;
            s->f3e = 0;
            s->f38 = 0;
        }
    }
}
