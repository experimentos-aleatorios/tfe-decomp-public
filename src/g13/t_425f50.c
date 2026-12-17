/*
 * probes/r_425f50/cand.c -- Clean C reconstruction of 0x00425f50 (117 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00425f50..0x00425fc5 (TU 13, GAME).
 * - __fastcall, ecx = this struct pointer.
 * - Advances angle field at +0x38 by 96, wraps/clamps at 1440 (0x5A0),
 *   looks up a table value by (old_angle / 48), stores to +0x36/+0x38.
 * - If past limit, clears +0x00 and returns; otherwise updates several
 *   fields and calls fn_425720(this, g_00a2d7ec, this->field_44, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj425f50 {
    short field_00;             /* +0x00 */
    char pad_02[0x1a];          /* +0x02..+0x1b */
    short field_1c;             /* +0x1c */
    short field_1e;             /* +0x1e */
    short field_20;             /* +0x20 */
    char pad_22[0x0a];          /* +0x22..+0x2b */
    short field_2c;             /* +0x2c */
    short field_2e;             /* +0x2e */
    short field_30;             /* +0x30 */
    char pad_32[0x04];          /* +0x32..+0x35 */
    short field_36;             /* +0x36 */
    short field_38;             /* +0x38 */
    char pad_3a[0x0a];          /* +0x3a..+0x43 */
    int field_44;               /* +0x44 */
} Obj425f50;

extern short g_00a31b10[];
extern int g_00a2d7ec;
extern short g_00a5c66a;

extern void __fastcall fn_425720(void *ecx, int edx, int a3, int a4);

void __fastcall t_425f50(Obj425f50 *self)
{
    short si;
    int idx;
    short dx;
    short ax;

    si = self->field_38;
    idx = (int)si / 96;
    dx = g_00a31b10[idx];
    ax = (short)(si + 0x60);
    self->field_38 = ax;
    self->field_36 = dx;
    if (ax > 0x5a0) {
        self->field_00 = 0;
        return;
    }
    {
        int a3;
        short v;

        a3 = self->field_44;
        self->field_2c = ax;
        ax = (short)(ax + ax);
        self->field_1c = 0;
        self->field_2e = ax;
        self->field_30 = ax;
        v = (short)(0x400 - g_00a5c66a);
        self->field_20 = 0x0c00;
        self->field_1e = v;
        fn_425720(self, g_00a2d7ec, a3, 0);
    }
}
