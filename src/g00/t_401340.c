/*
 * probes/r_401340/cand.c -- Clean C reconstruction of 0x00401340
 * (168 B code / 176 B span, GAME TU 0).
 *
 * PORT NOTES:
 * - Semantics: scales two 16-bit inputs by 80/100 with signed magic division,
 *   clamps to [0, 0x3fff], builds an S458210 on stack, and calls fn_458210.
 * - Inputs/outputs: __fastcall (short a, short b), void.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct S458210 {
    int field0;      /* +0x00 */
    char pad04[0xc]; /* +0x04 */
    short field10;   /* +0x10 */
    short field12;   /* +0x12 */
    char pad14[4];   /* +0x14 */
    int field18;     /* +0x18 */
    char pad1c[0xc]; /* +0x1c */
} S458210;

extern void __fastcall fn_458210(S458210 *p);

void __fastcall t_401340(short a, short b)
{
    struct {
        int x;
        int y;
        S458210 s;
    } loc;

    loc.x = (int)a * 80 / 100;
    loc.y = (int)b * 80 / 100;

    if (*(short *)&loc.x > 0x3fff)
        loc.x = 0x3fff;
    if (*(short *)&loc.y > 0x3fff)
        loc.y = 0x3fff;
    if (*(short *)&loc.x < 0)
        loc.x = 0;
    if (*(short *)&loc.y < 0)
        loc.y = 0;

    loc.s.field0 = 0x2c0;
    loc.s.field18 = 1;
    loc.s.field10 = *(short *)&loc.x;
    loc.s.field12 = *(short *)&loc.y;

    fn_458210(&loc.s);
}
