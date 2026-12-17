#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044a4c0..0x0044a685 (453 B code / 464 B span)
 * - TU: GAME / TU 24 | direct callers: 2
 * - Function: void __fastcall t_44a4c0(Entity *self) (ecx = self)
 */
typedef struct Entity {
    char pad0[0x30];
    int slots[48];            /* +0x30 */
    short flags[48];          /* +0xF0 */
    char pad1[0xb0];          /* to 0x200? 0xf0+96=0x150; need 0xb0 to 0x200 */
    int f200;                 /* +0x200 */
    int f204;                 /* +0x204 */
    int f208;                 /* +0x208 */
    char pad2[0xc];           /* to 0x218 */
    short f218;               /* +0x218 */
    short pad3;               /* +0x21a */
    short f21c;               /* +0x21c */
    char pad4[0x26];          /* to 0x244? */
    int field_244;            /* +0x244 */
    unsigned int flags248;    /* +0x248 */
    unsigned int field_24c;   /* +0x24c */
    unsigned int field_250;   /* +0x250 */
    char pad5[0x62];          /* to 0x2b6? */
    short field_2b6;          /* +0x2b6 */
    char pad6[0x4];           /* to 0x2bc */
    short f2bc;               /* +0x2bc */
    char pad7[0x2e];          /* to 0x2ec */
    unsigned char f2ec;       /* +0x2ec */
    char pad8[0x4];           /* to 0x2f1? */
    unsigned char field_2f1;  /* +0x2f1 */
    unsigned char f2f2;       /* +0x2f2 */
} Entity;

typedef struct S44a4c0_Vec {
    short x;
    short y;
    short z;
    short w;
} S44a4c0_Vec;

typedef struct S44a4c0_Out {
    short h0;
    short h1;
    short h2;
    short h3;
    int v;
    int pad;
} S44a4c0_Out;

extern int __fastcall fn_44a430(Entity *self, int a, int b);
extern void __fastcall fn_43b0f0(unsigned short idx, S44a4c0_Out *out);
extern void __fastcall fn_40c780(S44a4c0_Vec *v, int w);
extern void __fastcall fn_42f560(Entity *self, int v, unsigned int mask);
extern void __fastcall fn_44d2b0(Entity *self);
extern short g_00a362e0[];
extern short g_00a37c74;

void __fastcall t_44a4c0(Entity *self)
{
    register int count1;
    int count2;
    S44a4c0_Vec v;
    S44a4c0_Out out;
    short *flag;
    int *slot;
    int i;

    count1 = 0;
    i = 48;
    flag = self->flags;
    slot = self->slots;
    for (; i != 0; slot++, flag++, i--) {
        if (*slot != 0) {
            short ax = *flag;
            int mask = ax & 0x3f00;
            if (mask == 0) {
                ax = (short)(ax | 1);
                *flag = ax;
                count1++;
            }
        }
    }

    if (self->f2ec != 0) {
        return;
    }

    if ((self->flags248 & 0x600000) == 0) {
        if ((self->flags248 & 0x20000) != 0 && (self->flags248 & 0x4000) == 0) {
            fn_44a430(self, 0x1c, 0x1a);
            fn_44a430(self, 0x1b, 0x19);
        }
        return;
    }

    {

        self->f21c = 0;
        self->f218 = 0;
        self->f204 = 0;
        count2 = 0;
        for (i = 0; i < 48; i++) {
            if (self->slots[i] != 0) {
                short ax = self->flags[i];
                if ((ax & 0x3f00) == 0) {
                    if (fn_44a430(self, i, i)) {
                        count2++;
                    }
                }
            }
        }

        if ((self->flags248 & 0x400000) == 0 && count2 != 0 &&
            (self->flags248 & 0x800000) == 0) {
            unsigned int idx;

            self->flags248 |= 0x800000;
            fn_43b0f0(self->f2bc, &out);
            v.x = (short)(-(self->f200 >> 8));
            idx = (unsigned int)self->f2f2;
            v.z = (short)(self->f208 >> 8);
            v.y = (short)(-out.v);
            v.w = g_00a362e0[idx * 8];
            fn_40c780(&v, (int)g_00a37c74);
        }

        if (self->f204 < 0) {
            if (count2 != count1) {
                return;
            }
        }

        self->f204 = 0;

        if (self->flags248 & 1) {
            fn_42f560(self, 0x12, 0x80000);
        } else {
            fn_44d2b0(self);
        }
    }
}
