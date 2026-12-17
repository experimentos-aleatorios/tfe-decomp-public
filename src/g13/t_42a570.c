/*
 * Probe candidate for 0x0042a570
 */

typedef struct Obj42a570 {
    short field_00;
    short pad02;
    short field_04;
    short field_06;
    char  pad08[0x1c - 0x08];
    short field_1c;
    short field_1e;
    short field_20;
    char  pad22[0x2e - 0x22];
    short field_2e;
    short field_30;
    char  pad32[0x36 - 0x32];
    short field_36;
    char  pad38[0x40 - 0x38];
    int   field_40;
    int   field_44;
} Obj42a570;

extern short g_00a37c68;
extern short g_00a31a90[];
extern short g_00a5c66a;
extern int   g_00a2d7ec;

extern void __fastcall fn_42e740(int a, int b, int c, int d);
extern void __fastcall fn_425720(Obj42a570 *self, int edx_arg, int a, int b);

void __fastcall t_42a570(Obj42a570 *self)
{
    int half, val;

    if (self->field_40 != 0) {
        self->field_40 = self->field_40 - 1;
        return;
    }

    self->field_2e = (short)(self->field_2e + self->field_04);
    self->field_30 = self->field_2e;
    if (self->field_2e >= self->field_06) {
        self->field_00 = 0;
        return;
    }

    if (self->field_2e < self->field_06 / 5 && self->field_2e + 200 > self->field_06 / 5) {
        fn_42e740((int)g_00a37c68, 0x2666, 2, 0);
    }

    self->field_36 = g_00a31a90[0];
    half = self->field_06 / 2;
    if (self->field_2e > half) {
        val = (short)(self->field_2e - half);
        val = val * 15 / half;
        self->field_36 = (short)val;
        self->field_36 = g_00a31a90[(short)self->field_36];
    }

    self->field_1c = 0;
    self->field_1e = (short)(0x0400 - g_00a5c66a);
    self->field_20 = 0x0c00;
    fn_425720(self, g_00a2d7ec, self->field_44, 0);
}
