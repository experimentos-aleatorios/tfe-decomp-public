/*
 * cand.c -- reconstruction of 0x004327b0
 *
 * PORT NOTES:
 * - __fastcall entry: self pointer in ECX.
 * - Stack frame 0x2c: b (2B), spare (2B), id (4B), pair (16B), look (20B at esp+0x28).
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short i16;
typedef int i32;

typedef struct Entity Entity;
typedef struct Slot Slot;
typedef struct AnimInfo AnimInfo;

struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[6];
    short fieldA;
    short fieldC;
    unsigned char padE[22];
};

struct Slot {
    char pad0[0x1e];
    short id;
    char pad20[0xc];
    unsigned char flags;
    char pad2d[0x2c5];
    unsigned char field2f2;
};

struct Entity {
    char pad0[0x20];
    void *field_20;
    void *field_24;
    char pad28[0x7c];
    void *field_a4;
    void *field_a8;
    char padac[0x154];
    int field_200;
    int field_204;
    int field_208;
    char pad20c[0x24];
    void *field_230;
    char pad234[2];
    short field_236;
    char pad238[0x10];
    unsigned int field_248;
    unsigned int field_24c;
    char pad250[4];
    int field_254;
    char pad258[0x18];
    int field_270;
    char pad274[0x28];
    short field_29c;
    short field_29e;
    char pad2a0[0x16];
    short field_2b6;
    char pad2b8[0x3a];
    unsigned char field_2f2;
};

typedef struct Lookup {
    int flags;
    int field4;
    short value[2];
    unsigned short index[2];
    int pad10;
} Lookup;

typedef struct Pair {
    int a;
    int b;
    int pad8;
    int padc;
} Pair;

extern unsigned short g_004c6558;
extern Entity *g_004c6560;
extern int g_00a366b0;
extern int g_00a366c4;
extern unsigned short g_00a2da54;
extern unsigned short g_00a2da56;
extern AnimInfo *g_00a2fa00;
extern int g_00a362a8[];
extern void *g_00a5c680;
extern unsigned short g_00a5c7b4;
extern Slot *g_00a312e4[];

extern int  __fastcall fn_434f00(short *a, short *b);
extern int  __fastcall fn_435110(short *a);
extern void __fastcall fn_432610(Entity *self);
extern void __fastcall fn_415290(Slot *s, int n);
extern int  __fastcall fn_4412f0(Entity *self, int x, int y, Lookup *out);
extern void __fastcall fn_441290(Entity *self, int idx);
extern void __fastcall fn_43b0f0(int id, Lookup *out);
extern void __fastcall fn_409ca0(Entity *self, int n);
extern void __fastcall fn_40d030(void *p, int n);
extern void __fastcall fn_40d350(Entity *self, int a, int b, int c);
extern void __fastcall fn_44a690(Entity *self, int x, short y);
extern void __fastcall fn_44e920(Entity *self, void *field20, void *addr, void *field230);
extern void __fastcall fn_40c380(Entity *self, void *src, Pair *out);

int __fastcall t_4327b0(Entity *self)
{
    short spare;
    short b;
    int id;
    Pair pair;
    Lookup look;
    int v;
    Slot **it;

    if (g_004c6558 == 5 || g_004c6558 == 13) {
        id = fn_435110(&b);
    } else {
        id = fn_434f00(&b, &spare);
    }

    if ((short)id == -1) {
        return 1;
    }

    fn_432610(self);

    it = g_00a312e4;
    while ((int)it < (int)&g_00a312e4[432]) {
        Slot *s = *it;
        if (s != 0) {
            s->flags &= 0xdf;
            if (g_004c6558 == 14 && s->id == 0x163) {
                fn_415290(s, 5);
            }
            if (g_004c6558 == 4 && self->field_2f2 == 0 &&
                s->id == 0x1b4 && g_00a366c4 != 0) {
                fn_415290(s, 5);
            }
        }
        it++;
    }

    if (g_00a366b0 == 0 && g_004c6558 != 5 && g_004c6558 != 13) {
        self->field_200 = (int)g_00a2da56 << 8;
        self->field_208 = (int)g_00a2da54 << 8;
        if (fn_4412f0(self, self->field_200 >> 8, self->field_208 >> 8, &look) != 0) {
            v = look.field4;
            goto chosen;
        }
    } else {
        int idx;
        idx = (short)id;
        self->field_200 = -((int)g_00a2fa00[idx].fieldA) << 8;
        self->field_208 = ((int)g_00a2fa00[idx].fieldC) << 8;
    }
    v = id;
chosen:

    self->field_29c = (short)(self->field_200 >> 8);
    self->field_29e = (short)(self->field_208 >> 8);
    *(short *)((char *)self->field_20 + 0x44) = spare;
    *(short *)((char *)*(void **)((char *)self->field_20 + 4) + 0x40) = 0;
    fn_441290(self, (short)v);
    fn_43b0f0(v, &look);

    {
        unsigned int flags;
        flags = look.flags;
        if ((flags & 0x1000) != 0) {
            if (b != 0 || (flags & 0x4000) == 0) {
                self->field_248 |= 0x10000;
                self->field_2b6 = look.value[1];
                self->field_254 = g_00a362a8[look.index[1]];
                goto after_flags;
            }
        }
        if ((flags & 0x4000) != 0) {
            if (b == 0 || (flags & 0x1000) == 0) {
                self->field_248 &= ~0x10000u;
                self->field_2b6 = look.value[0];
                self->field_254 = g_00a362a8[look.index[0]];
            }
        }
    }
after_flags:

    self->field_204 = -((int)self->field_2b6) << 4;

    if (self->field_a4 != 0) {
        fn_409ca0(self, 0);
        self->field_24c |= 0x1000;
        fn_40d030(self->field_24, 0);
        fn_40d350(self, self->field_270, 0, 0);
        fn_44a690(g_004c6560, g_004c6560->field_200 >> 8,
                  (short)(g_004c6560->field_208 >> 8));
        {
            Entity *pl = g_004c6560;
            void *a20 = pl->field_20;
            void *a230 = (void *)((char *)pl + 0x230);
            fn_44e920(pl, a20, &g_00a5c680, a230);
        }
        fn_40c380(self, self->field_a8, &pair);
        fn_40c380(self, self->field_a4, &pair);
        self->field_204 = -(((int)self->field_2b6 << 4) + pair.b);
    }

    self->field_248 |= 0x400;
    g_00a5c7b4 &= 0xbf2f;
    self->field_236 = 0;
    return 0;
}
