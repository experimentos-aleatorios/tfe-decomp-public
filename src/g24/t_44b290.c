#include <io.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044b290 (564 B code / 576 B span), GAME/TU 24.
 * - void __fastcall t_44b290(void): operates on global g_004c6560.
 * - Uses abs() intrinsic. Stack frame 0x20.
 */

typedef struct Obj44b290 {
    char pad000[0x20];
    void *field_20;               /* 0x20 */
    char pad024[0xc8];
    void *field_ec;               /* 0xec */
    char pad0f0[0x5e];
    unsigned char field_14e;      /* 0x14e */
    char pad14f[0x99];
    int field_1e8;                /* 0x1e8 */
    char pad1ec[0x14];
    int field_200;                /* 0x200 */
    char pad204[0x04];
    int field_208;                /* 0x208 */
    char pad20c[0x38];
    int field_244;                /* 0x244 */
    unsigned int field_248;       /* 0x248 */
    unsigned int field_24c;       /* 0x24c */
    char pad250[0x44];
    unsigned int field_294;       /* 0x294 */
    char pad298[0x10];
    short field_2a8;              /* 0x2a8 */
    char pad2aa[0x0e];
    short field_2b8;              /* 0x2b8 */
    short field_2ba;              /* 0x2ba */
    unsigned short field_2bc;     /* 0x2bc */
    char pad2be[0x2c];
    unsigned char field_2ea;      /* 0x2ea */
    unsigned char field_2eb;      /* 0x2eb */
} Obj44b290;

typedef struct PageSlot44b290 {
    void *field_00;
    char pad04[0x28];
    unsigned char field_2c;
} PageSlot44b290;

typedef struct PageInfo44b290 {
    char pad00[0x28];
    short field_28;
} PageInfo44b290;

extern Obj44b290 *g_004c6560;
extern PageSlot44b290 *g_00a312e4[];
extern short g_00a5c660;
extern short g_00a5c664;
extern int g_00a5c760;
extern int g_00a5c768;

extern void __fastcall fn_44a4c0(Obj44b290 *self);
extern void __fastcall fn_40b8a0(Obj44b290 *self);
extern int __fastcall fn_4412f0(Obj44b290 *self, int x, int z, void *out);
extern void __fastcall fn_44ad30(Obj44b290 *self, void *out, int x, int z);
extern void __fastcall fn_40c380(Obj44b290 *self, int field1e8, void *out);
extern void __fastcall fn_4098b0(Obj44b290 *self);
extern void __fastcall fn_410b30(Obj44b290 *self);
extern void __fastcall fn_44b4d0(Obj44b290 *self);
extern int __fastcall fn_44bf60(Obj44b290 *self, int zero);
extern void __fastcall fn_446e90(Obj44b290 *self, void *link, int cellId);
extern void __fastcall fn_4471b0(Obj44b290 *self, void *shadow, int cellId);
extern void __fastcall fn_44b650(Obj44b290 *self, void *out, int cellId);
extern void __fastcall fn_4382b0(Obj44b290 *self);
extern void __fastcall fn_434e30(Obj44b290 *self);
extern void __fastcall fn_434de0(Obj44b290 *self, unsigned int flags248, int pageId);

void __fastcall t_44b290(void)
{
    Obj44b290 *self;
    self = g_004c6560;
    if (self != 0) {
        unsigned int flags;
        int x;
        int z;
        int axial;
        char out[0x10];

        flags = self->field_248;
        flags &= ~0x00040000u;
        self->field_248 = flags;
        fn_44a4c0(self);
        fn_40b8a0(self);

        x = self->field_200 >> 8;
        z = self->field_208 >> 8;
        axial = ((short)g_00a5c660 - x) * g_00a5c760 - (z + (short)g_00a5c664) * g_00a5c768;

        if (fn_4412f0(self, x, z, out) != 0) {
            if (*(unsigned short *)(out + 4) != self->field_2bc) {
                int i;
                for (i = 0; i < 432; i++) {
                    PageSlot44b290 *slot;
                    slot = g_00a312e4[i];
                    if (slot != 0) {
                        PageInfo44b290 *info;
                        info = (PageInfo44b290 *)slot->field_00;
                        if (info != 0) {
                            short id;
                            id = info->field_28;
                            id &= ~0x2000;
                            if ((short)self->field_2bc == id) {
                                slot->field_2c &= 0xDFu;
                            }
                        }
                    }
                }
            }
            fn_44ad30(self, out, x, z);
        } else {
            char depthOut[0x10];
            fn_40c380(self, self->field_1e8, depthOut);
            if (self->field_2a8 - (*(int *)(depthOut + 4) >> 4) <= self->field_2ba) {
                if ((self->field_294 & 0x1000u) != 0 || (self->field_248 & 0x20u) != 0) {
                    unsigned int f;
                    self->field_248 |= 0x420u;
                    self->field_2b8 = 0;
                    fn_4098b0(self);
                    self->field_294 &= ~0x1800u;
                    f = self->field_248;
                    f &= ~0x20u;
                    self->field_248 = f;
                    fn_410b30(self);
                }
            }
        }

        self->field_2ea = (unsigned char)(x / 512);
        self->field_2eb = (unsigned char)(z / 512);

        if (self->field_20 != 0) {
            if (abs(axial) < 0x160000) {
                fn_44b4d0(self);
                if ((self->field_24c & 0x10u) == 0) {
                    int cellId;
                    cellId = fn_44bf60(self, 0);
                    self->field_244 = cellId;
                    fn_446e90(self, self->field_20, cellId);
                    if (self->field_ec != 0) {
                        if ((self->field_14e & 1) != 0) {
                            fn_4471b0(self, self->field_ec, self->field_244);
                        }
                    }
                }
                if ((self->field_248 & 0x122A0000u) == 0) {
                    fn_44b650(self, out, self->field_244);
                }
                self->field_248 |= 0x40000u;
            }
            fn_4382b0(self);
            fn_434e30(self);
            fn_434de0(self, self->field_248, (int)(short)self->field_2bc);
        }
    }
}
