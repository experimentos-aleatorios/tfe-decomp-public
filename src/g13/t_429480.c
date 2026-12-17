/*
 * probes/r_429480/READABLE.c -- Clean C reconstruction of 0x00429480 (83 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00429480..0x004294e0 (TU 13, GAME).
 * - Semantics: If the short at +0x38 equals 0x10, clears the short at +0; otherwise advances +0x38
 *   by 2, looks up a replacement in g_00a31b30, stores it at +0x36, resets +0x1c/+0x1e/+0x20,
 *   and calls fn_425720(this, g_00a2d7ec, this->+0x44, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 83/83 code bytes, 0 differing, lawcheck --strict-code CLEAN, verify --plant OK.
 */

typedef struct Obj429480 {
    short state;                 /* 0x00 */
    unsigned char pad_02[0x1c - 0x02];
    short field_1c;              /* 0x1c */
    short field_1e;              /* 0x1e */
    short field_20;              /* 0x20 */
    unsigned char pad_22[0x36 - 0x22];
    short field_36;              /* 0x36 */
    short field_38;              /* 0x38 */
    unsigned char pad_3a[0x44 - 0x3a];
    int field_44;                /* 0x44 */
} Obj429480; /* sizeof >= 0x48 */

extern short g_00a31b30[];
extern short g_00a5c66a;
extern int g_00a2d7ec;
extern void __fastcall fn_425720(Obj429480 *p, int a, int b, int c);

void __fastcall t_429480(Obj429480 *p)
{
    short v;
    int idx;
    short gv;

    v = p->field_38;
    if (v == 0x10) {
        p->state = 0;
        return;
    }

    idx = v;
    gv = g_00a31b30[idx];

    p->field_38 = v + 2;
    p->field_36 = gv;
    p->field_1c = 0;
    p->field_1e = (short)(0x400 - g_00a5c66a);
    p->field_20 = (short)0xc00;

    fn_425720(p, g_00a2d7ec, p->field_44, 0);
}
