/*
 * src/g16/t_431fc0.c
 * TU 16, GAME. PC.EXE VA 0x00431fc0.
 * PORT NOTES: __fastcall update helper. Scalars first in stack order
 * (s10/s12/flag/saved at 0x10/0x12/0x14/0x18) followed by one block holding the
 * 0x1c shorts and the 0x24/0x2c scratch pairs used by fn_4317b0/fn_431230.
 */
typedef struct Object Object;
typedef struct Model Model;

typedef struct ModelInner { unsigned char pad0[0x46]; unsigned char idx46; } ModelInner;
struct Model { unsigned char pad0[4]; ModelInner *field4; };

struct Object {
    unsigned char pad0[0x0c];
    int field0c;
    int field10;
    unsigned char pad14[0x0c];
    Model *field20;
    unsigned char pad24[0x30];
    Model *field54;
    unsigned char pad58[0x96];
    short field_ee[0xad];
    unsigned int field248;
    unsigned char pad24c[0x86];
    short field2d2;
    short field2d4;
    unsigned char pad2d6[0x1d];
    unsigned char field2f3;
};

typedef struct Vec {
    short v1c;
    short v1e;
    short v20;
    short pad;
    int t24[2];
    int t28[2];
} Vec;

extern Object *g_004c6560;
extern int g_00a371e4;
extern int g_00a371ec;
extern short g_00a371e8;
extern int g_00a371f4;
extern short g_00a37214;
extern short g_00a3723e;
extern int g_00a37240;
extern short g_00a37244;

extern short __fastcall fn_41ad00(void *owner);
extern void __fastcall fn_40c460(Model *m, short *out);
extern void __fastcall fn_41ad30(Object *self, short *out1, short *out2);
extern short __fastcall fn_40d010(int x);
extern short __fastcall fn_40cff0(int x);
extern int __fastcall fn_4317b0(Object *self, int ediVal, int a, short *b, void *c);
extern int __fastcall fn_431230(Object *self, int zero, int ediVal, int constVal, short *v1c, void *tmp24);
extern void * __fastcall fn_424b60(void *obj, int type, int a, int b);
extern void __fastcall fn_431150(Object *o, int ediVal, short p1, short p2);
extern void __fastcall fn_4311d0(Object *self, int a, short b, short c);

void __fastcall t_431fc0(Object *self, int dir)
{
    short s10;
    short s12;
    int flag;
    int sin12;
    int cos12;
    Vec b;
    short cv;
    short r1;
    short r2;
    int ediVal;
    int idx;
    Model *p20;

    flag = 0;
    g_00a371f4 = 0;
    g_00a371e4 = 0;
    if (g_004c6560 == 0) {
        return;
    }

    fn_41ad00(self);
    fn_40c460(self->field54, &b.v1c);
    fn_41ad30(self, &s12, &s10);

    sin12 = ((int)fn_40d010(s12) * 3050) >> 14;

    cos12 = ((int)fn_40cff0(s12) * 3050) >> 14;

    cv = (short)fn_40cff0(s10);
    if (cv != 0) {
        cv = (short)(((int)fn_40d010(s10) * 3050) / (int)fn_40cff0(s10));
    }

    b.v1c = (short)(b.v1c + ((short)sin12 / 32));
    b.v1e = (short)(b.v1e - ((short)cv / 32));
    b.v20 = (short)(b.v20 - ((short)cos12 / 32));

    p20 = self->field20;
    ediVal = (dir != 0) ? 30 : 20;

    self->field2d4 = 0;
    self->field2d2 = 0;
    self->field0c = 0;
    self->field10 = 0;
    self->field248 &= ~0x300u;
    idx = p20->field4->idx46;
    {
        short *q = &self->field_ee[idx];
        *q &= ~2;
    }

    r1 = (short)fn_4317b0(self, (short)ediVal, 0x790000, &b.v1c, b.t28);
    r2 = (short)fn_431230(self, 0, (short)ediVal, 0x15f90, &b.v1c, b.t24);

    if (g_00a371e4 != 0) {
        if (g_00a371f4 == 0 || g_00a37240 < g_00a371ec + 0x32) {
            flag = 1;
            fn_424b60((void *)0, 0x18, g_004c6560->field2f3 + 1, self->field2f3);
            fn_431150(self, g_00a371e4, g_00a37244, g_00a371e8);
        }
    }

    if (g_00a371f4 != 0) {
        if (g_00a371e4 == 0 || g_00a371ec < g_00a37240 + 0x32) {
            if ((short)flag == 0) {
                void *p = r2 ? b.t24 : 0;
                fn_424b60(p, 0x18, 0, self->field2f3);
            }
            flag = 1;
            fn_4311d0(self, g_00a371f4, g_00a3723e, g_00a37214);
        }
    }

    if ((short)flag == 0) {
        if (r1) {
            fn_424b60(b.t28, 0x18, 0, self->field2f3);
        } else if (r2) {
            fn_424b60(b.t24, 0x18, 0, self->field2f3);
        } else {
            fn_424b60((void *)0, 0x18, 0, self->field2f3);
        }
    }
}
