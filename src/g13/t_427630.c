/*
 * PORT NOTES (r_427630 / TU 13):
 * - __fastcall, self in ECX. Updates entity effect: advances timer, computes
 *   camera-relative offsets, calls fn_422d50, builds 4-vertex quad, calls fn_425880
 *   with color params depending on field_38 & 2, interpolates field_20 toward
 *   field_34 by 1/49 step with 0xFFF angle wrap, updates field_40, and propagates
 *   rotation to linked 0x0E entity if field_3a set.
 */

typedef struct Ctx427630 {
    char pad0[0x20];
    int f20;
    char pad1[0x1dc];
    int f200;
    int f204;
    int f208;
    char pad2[0x38];
    int f244;
} Ctx427630;

typedef struct SVector {
    short x;
    short y;
    short z;
    short pad;
} SVector;

typedef struct Self427630 {
    short code;
    char pad02[0x04];
    short field_06;
    Ctx427630 *ctx;
    char pad0c[0x08];
    short field_14;
    short field_16;
    short field_18;
    char pad1a[0x04];
    short field_1e;
    short field_20;
    char pad22[0x12];
    short field_34;
    short pad36;
    short field_38;
    short field_3a;
    short field_3c;
    short field_3e;
    int field_40;
} Self427630;

typedef struct Ent427630 {
    short code;
    char pad02[0x1a];
    short f1c;
    short f1e;
    short f20;
    char pad22[0x26];
} Ent427630;

extern int g_00a2d814;
extern unsigned short g_00a365e2;
extern unsigned short g_00a3660e;
extern short g_00a5c66a;
extern Ent427630 *g_00a366ac;

extern void __fastcall fn_422d50(Self427630 *self);
extern void __fastcall fn_425880(SVector *a, SVector *b, SVector *c, SVector *d,
                                 unsigned int e, unsigned int f, unsigned int g,
                                 unsigned int h, unsigned int i, int j);

void __fastcall t_427630(Self427630 *self) {
    Ctx427630 *ctx = self->ctx;
    int v;
    short oldAngle;
    short f34;
    SVector vec[4];

    if (ctx->f244 == 0 || ctx->f20 == 0 || self->field_3e > self->field_06) {
        self->code = 0;
        return;
    }

    self->field_3e = (short)(self->field_3e + 1);

    v = -ctx->f200;
    self->field_14 = (short)(v >> 8);
    v = ctx->f204;
    self->field_16 = (short)(v >> 4);
    v = ctx->f208;
    self->field_18 = (short)(v >> 8);
    self->field_1e = (short)(-g_00a5c66a);

    fn_422d50(self);

    vec[0].z = 0;
    vec[1].z = 0;
    vec[2].z = 0;
    vec[3].z = 0;
    vec[0].x = 100;
    vec[2].x = 100;

    v = self->field_40 >> 4;
    if (v >= 100) v = 100;
    vec[1].x = (short)(100 - v);
    vec[3].x = (short)(100 - v);

    vec[0].y = self->field_3c;
    vec[2].y = (short)(-self->field_3c);
    vec[3].y = (short)(-self->field_3c);

    if (self->field_38 & 2) {
        vec[1].y = self->field_3c;
        fn_425880(&vec[3], &vec[2], &vec[1], &vec[0], 0x808080,
                   ((unsigned int)g_00a3660e << 16) | 0x5f00,
                   ((unsigned int)(g_00a365e2 - 1) << 16) | 0x205f5f,
                   0x4000, 0x405f, g_00a2d814);
    } else {
        vec[1].y = self->field_3c;
        fn_425880(&vec[3], &vec[2], &vec[1], &vec[0], 0x808080,
                   ((unsigned int)g_00a3660e << 16) | 0x4000,
                   ((unsigned int)(g_00a365e2 - 1) << 16) | 0x20405f,
                   0x5f00, 0x5f5f, g_00a2d814);
    }

    oldAngle = self->field_20;
    f34 = self->field_34;
    self->field_38 = (short)(self->field_38 + 1);
    v = f34 - oldAngle;
    v &= 0xfff;
    if (v <= -0x800)
        v += 0x1000;
    else if (v >= 0x7ff)
        v -= 0x1000;
    {
        int step = v / 49;
        int f40 = self->field_40;
        self->field_20 = (short)(oldAngle + step);
        self->field_40 = f40 + f40 + 0x49;
    }

    if (self->field_3a == 0)
        return;

    {
        Ent427630 *ent = &g_00a366ac[self->field_3a - 1];
        if (ent->code == 0x0e) {
            ent->f1c = 0;
            ent->f1e = self->field_1e;
            ent->f20 = self->field_20;
        }
    }
    return;
}
