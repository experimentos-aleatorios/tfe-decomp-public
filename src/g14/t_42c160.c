/*
 * probes/r_42c160/READABLE.c -- Clean C reconstruction of 0x0042c160 (95 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042c160..0x0042c1c0 (TU 14, GAME).
 * - Semantics: Given two nonzero ints (a, b) via fastcall (ecx=first, edx=second),
 *   scans an 8-entry table at 0x00a37d80 (stride 0x64) for a free slot whose +0x62
 *   word is zero; if found, records a/b, calls fn_40c460(b, &slot->buf0) (0x40c460),
 *   zeroes fields at +0x58..+0x60, sets slot->+0x62 = 1, returns 1. Otherwise returns 0.
 *   Returns 0 early if either argument is zero or no free slot remains.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry {
    int a;            /* +0x00 */
    int b;            /* +0x04 */
    unsigned char pad[0x48]; /* +0x08..+0x4f */
    int buf0;         /* +0x50 */
    int buf1;         /* +0x54 */
    short s58;        /* +0x58 */
    short s5a;        /* +0x5a */
    short s5c;        /* +0x5c */
    short s5e;        /* +0x5e */
    short s60;        /* +0x60 */
    short s62;        /* +0x62 (active flag) */
} Entry; /* sizeof == 0x64 */

extern Entry g_00a37d80[8];
extern void __fastcall fn_40c460(int, void *);

short __fastcall t_42c160(int a, int b)
{
    Entry *p;
    int i;
    if (a == 0) return 0;
    if (b == 0) return 0;
    for (i = 0; i < 8; i++) {
        p = &g_00a37d80[i];
        if (p->s62 == 0) {
            p->a = a;
            p->b = b;
            fn_40c460(b, &p->buf0);
            p->s5e = 0;
            p->s60 = 0;
            p->s5c = 0;
            p->s5a = 0;
            p->s58 = 0;
            p->s62 = 1;
            return 1;
        }
    }
    return 0;
}
