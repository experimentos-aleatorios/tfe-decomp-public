/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00426a40..0x00426b10 (TU 13, 202 B code / 208 B span).
 * - Semantics: Updates particle velocity/position, steps animation frame (0..9),
 *   updates sprite UV via fn_425830, and submits transform via fn_425720.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a2d7ec;
extern short g_00a5c66a;
extern void __fastcall fn_425720(void *self, int a2, int a3, int a4);
extern void __fastcall fn_425830(void *p, int x, int a, int b, int c, int d);

typedef struct Inner426a40 {
    unsigned char pad00[0x38];
    void *sprite;
} Inner426a40;

typedef struct Holder426a40 {
    int pad00;
    Inner426a40 *inner;
} Holder426a40;

struct Obj {
    short field_00;
    short pad02;
    short field_04;
    char pad06[10];
    Holder426a40 *field_10;
    short field_14;
    short field_16;
    short field_18;
    short pad1a;
    short field_1c;
    short field_1e;
    short field_20;
    short pad22;
    short field_24;
    short field_26;
    short field_28;
    char pad2a[14];
    short field_38;
    char pad3a[6];
    int field_40;
    int field_44;
};

void __fastcall t_426a40(struct Obj *self)
{
    short ax = self->field_24;
    short cx = self->field_28;
    short dx = self->field_26;
    short di = self->field_38;
    int ebx = self->field_44;

    self->field_14 -= ax;
    self->field_18 -= cx;
    self->field_16 -= dx;

    if (di < 8) {
        di += 3;
        self->field_38 = di;
    }

    di = self->field_38;
    di = (short)(di >> 5);
    ax = (short)(ax >> 1);
    di = (short)(di + dx);
    self->field_24 = ax;
    {
        int eax = self->field_40;
        self->field_26 = di;
        cx = (short)(cx >> 1);
        self->field_28 = cx;
        if (eax == 4) {
            self->field_04++;
            ax = self->field_04;
            self->field_40 = 0;
            if (ax == 10) {
                self->field_00 = 0;
                return;
            }
        } else {
            self->field_40 = eax + 1;
        }
    }

    {
        int q = (self->field_04 & 3) << 5;
        int r = (self->field_04 & 0xc) * 8 + 0x20;

        fn_425830(self->field_10->inner->sprite, q, r, 0x1f, 0x1f, 0);
    }

    self->field_1c = 0;
    self->field_1e = (short)(0x400 - g_00a5c66a);
    self->field_20 = 0x0c00;
    fn_425720(self, g_00a2d7ec, ebx, 1);
}
