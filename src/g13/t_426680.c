/*
 * src/g13/t_426680.c -- Clean C reconstruction of 0x00426680 (199 B code / 208 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00426680..0x00426750 (TU 13, GAME).
 * - Semantics: Sprite/particle frame animation tick — every 3rd tick advances
 *   sub-frame field_38 (0..7) and phase field_3c (deactivating field_00 at phase 3),
 *   clamps table index field_3e <= 15, updates UV coordinates via fn_425830,
 *   updates scale/offset fields from g_00a31b70 / g_00a5c66a, and submits via fn_425720.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a2d7ec;
extern short g_00a5c66a;
extern short g_00a31b70[];

struct Obj;
extern void __fastcall fn_425720(struct Obj *self, int a2, int a3, int a4);
extern void __fastcall fn_425830(int ctx, int b, int a1, int a2, int a3, unsigned short flag);

struct Obj {
    short field_00;
    short pad02;
    short field_04;
    char pad06[0x0a];
    int *field_10;
    char pad14[0x08];
    short field_1c;
    short field_1e;
    short field_20;
    char pad22[0x14];
    short field_36;
    short field_38;
    short pad3a;
    short field_3c;
    short field_3e;
    int field_40;
    int field_44;
};

void __fastcall t_426680(struct Obj *self)
{
    short f4;
    int edxval;
    int computed;

    if (self->field_40 == 3) {
        self->field_40 = 0;
        if (++self->field_38 == 8) {
            short v = self->field_3c;
            if (v == 3) {
                self->field_00 = 0;
                return;
            }
            v++;
            self->field_38 = 0;
            self->field_3c = v;
        }
        if (self->field_3c >= 1) {
            self->field_3e++;
            if (self->field_3e > 15)
                self->field_3e = 15;
        }
    }

    edxval = ((self->field_38 & 3) + 4) << 4;
    computed = (self->field_38 & 4) * 8 + 0xc0;
    f4 = self->field_04;

    fn_425830(((int *)self->field_10[1])[14], edxval, computed, 15, 31, f4);

    self->field_40 = self->field_40 + 1;
    self->field_36 = g_00a31b70[self->field_3e];
    self->field_1c = 0;
    self->field_1e = (short)(0x400 - g_00a5c66a);
    self->field_20 = 0x0c00;
    fn_425720(self, g_00a2d7ec, self->field_44, 0);
}
