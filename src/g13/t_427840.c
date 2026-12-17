/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00427840..0x00427a40 (TU 13, 512 B span).
 * - Semantics: Updates beam/ribbon quad vertices from parent entity position & phase,
 *   submits textured quad via fn_425880, and advances phase counter.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct Node427840 {
    short word0;
    char pad[0x3e];
    int field_40;
    int pad_44;
} Node427840;

typedef struct Obj427840 {
    char pad00[0x20];
    int field_20;
    char pad24[0x1dc];
    int field_200;
    int field_204;
    int field_208;
    char pad20c[0x38];
    int field_244;
} Obj427840;

typedef struct Self427840 {
    short field_0;
    char pad02[0x02];
    short field_4;
    short field_6;
    Obj427840 *obj;
    char pad0c[0x08];
    short field_14;
    short field_16;
    short field_18;
    char pad1a[0x04];
    short field_1e;
    short field_20;
    char pad22[0x16];
    short field_38;
    short field_3a;
    short field_3c;
    short field_3e;
    int field_40;
} Self427840;

typedef struct SVector { short x; short y; short z; short pad; } SVector;

extern Node427840 *g_00a366ac;
extern int g_00a2d814;
extern unsigned short g_00a365e2;
extern unsigned short g_00a3660e;

extern int __fastcall fn_418dd0(void);
extern void __fastcall fn_422d50(Self427840 *self);
extern void __fastcall fn_425880(SVector *v1, SVector *v3, SVector *v0, SVector *v2, unsigned int color, unsigned int uv0, unsigned int uv1, unsigned int uv2, unsigned int uv3, int ot);

void __fastcall t_427840(Self427840 *self) {
    SVector v[4];
    Obj427840 *obj = self->obj;
    Node427840 *node = &g_00a366ac[self->field_3a - 1];
    short cx;
    int edi;
    int zero = 0;

    if (obj->field_244 == zero || obj->field_20 == zero) {
        self->field_0 = (short)zero;
        return;
    }
    cx = self->field_3e;
    if (cx > self->field_6) {
        self->field_0 = (short)zero;
        return;
    }
    if (node->word0 != 0x0f) {
        self->field_0 = (short)zero;
        return;
    }

    cx++;
    edi = self->field_40;
    self->field_3e = cx;
    self->field_14 = (short)(-(obj->field_200) >> 8);
    self->field_16 = (short)(obj->field_204 >> 4);
    edi >>= 4;
    self->field_18 = (short)(obj->field_208 >> 8);
    if (edi >= 0x44) edi = 0x44;

    {
        short val = self->field_3c;
        short neg = (short)(-val);
        v[0].z = (short)zero;
        v[1].z = (short)zero;
        v[2].z = (short)zero;
        v[3].z = (short)zero;
        v[2].y = neg;
        v[3].y = neg;
        v[0].y = val;
        v[1].y = val;
    }

    {
        int t = node->field_40 << 12;
        self->field_20 = (short)(t / 65536 + 0x400);
    }

    if (self->field_4 != (short)zero) {
        self->field_1e = (short)(fn_418dd0() & 0xfff);
        v[1].x = 0x20;
        v[3].x = 0x20;
        v[0].x = (short)(0x64 - edi);
        v[2].x = (short)(0x64 - edi);
        edi = 0x646464;
    } else {
        v[0].x = 0x20;
        v[2].x = 0x20;
        v[1].x = (short)(0x64 - edi);
        v[3].x = (short)(0x64 - edi);
        edi = 0x808080;
    }

    fn_422d50(self);

    if (self->field_38 & 2) {
        fn_425880(&v[3], &v[2], &v[1], &v[0], edi,
            ((unsigned int)g_00a3660e << 16) | 0x5f00,
            (((unsigned int)g_00a365e2 + 0xffff) << 16) | 0x205f5f,
            0x4000, 0x405f, g_00a2d814);
    } else {
        fn_425880(&v[3], &v[2], &v[1], &v[0], edi,
            ((unsigned int)g_00a3660e << 16) | 0x4000,
            (((unsigned int)g_00a365e2 + 0xffff) << 16) | 0x20405f,
            0x5f00, 0x5f5f, g_00a2d814);
    }

    {
        int tmp = self->field_40;
        self->field_38++;
        self->field_40 = tmp * 2 + 0x49;
    }
}
