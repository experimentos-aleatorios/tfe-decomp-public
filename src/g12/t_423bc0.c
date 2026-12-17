/*
 * probes/r_423bc0/READABLE.c -- Clean C reconstruction of 0x00423bc0 (92 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00423bc0..0x00423c20 (TU 12, GAME).
 * - Semantics: Looks up a pointer in g_00a30b5c[index]; if null, returns. Otherwise
 *   fills the pointed-at record p (first arg in edx) with constants (type tag 0x000f,
 *   0x400 extents, zeroed counters/flags) and calls fn_42e740(g_00a37ca6, 0x2666, 0, q).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B (92 code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Rec423bc0 {
    short type;            /* 0x00: set to 0x000f */
    unsigned char pad02[2];/* 0x02 */
    short field_04;        /* 0x04: cleared */
    short field_06;        /* 0x06: cleared */
    void *ptr;             /* 0x08: g_00a30b5c[index] */
    int field_0c;          /* 0x0c: cleared */
    unsigned char pad10[12]; /* 0x10 */
    short field_1c;        /* 0x1c: set to 0x0400 */
    short field_1e;        /* 0x1e: set to 0x0400 */
    short field_20;        /* 0x20: cleared */
    unsigned char pad22[22]; /* 0x22 */
    short field_38;        /* 0x38: cleared */
    short pad3a;           /* 0x3a */
    short field_3c;        /* 0x3c: cleared */
    short field_3e;        /* 0x3e: cleared */
    int field_40;          /* 0x40: cleared */
    int field_44;          /* 0x44: cleared */
} Rec423bc0; /* sizeof == 0x48 */

extern void *g_00a30b5c[];
extern short g_00a37ca6;
extern void __fastcall fn_42e740(int, int, int, void *);

void __fastcall t_423bc0(int unused0, Rec423bc0 *p, int unused1, int index)
{
    void *q;

    q = g_00a30b5c[index];
    if (q == 0)
        return;

    p->ptr = q;
    p->field_0c = 0;
    p->type = 0x000f;
    p->field_1e = 0x0400;
    p->field_1c = 0x0400;
    p->field_3e = 0;
    p->field_38 = 0;
    p->field_44 = 0;
    p->field_06 = 0;
    p->field_04 = 0;
    p->field_3c = 0;
    p->field_40 = 0;
    p->field_20 = 0;

    fn_42e740(g_00a37ca6, 0x2666, 0, q);
}
