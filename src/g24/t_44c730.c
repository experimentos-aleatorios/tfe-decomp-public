#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/* PB0 inspect
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044c730..0x0044ca4f (__fastcall, 796 B / 800 B span)
 * - Scans g_00a312e4[0..431] for a nearby visible object (flags24&4, b2c&3==3).
 *   Computes vertical/horizontal distance and angle, gates with fn_44bed0.
 *   On hit sets g_00a2d880..g_00a2d898 and calls fn_441530(4, z>>8).
 *   If close enough (<0x4c90 and best so far) searches for a conflicting
 *   same-type object; conflict returns 0 with g_00a371c8/c4/cc set.
 *   Otherwise applies AnimInfo-driven state update on self and continues.
 * - Compiler: MSVC 5.0 SP3 /nologo /Gr /O2 /c
 */
typedef struct Obj44 {
    char pad0[0x0c];
    short x;              /* +0x0c */
    short y;              /* +0x0e */
    short z;              /* +0x10 */
    char pad12[0x12];
    unsigned int flags24; /* +0x24 */
    unsigned char flags28;/* +0x28 */
    char pad29[3];
    unsigned char b2c;    /* +0x2c */
    char pad2d[5];
    unsigned short typeId;/* +0x32 */
} Obj44;

typedef struct Inner20 {
    char pad0[0x40];
    short field40;        /* +0x40 */
} Inner20;

typedef struct Sub20 {
    char pad0[4];
    Inner20 *p4;          /* +0x04 */
} Sub20;

typedef struct Entity44 {
    char pad0[0x14];
    Obj44 *field_14;         /* +0x14 */
    char pad18[8];
    Sub20 *field_20;         /* +0x20 */
    char pad24[0x1dc];
    int field_200;           /* +0x200 */
    int field_204;           /* +0x204 */
    int field_208;           /* +0x208 */
    char pad20c[0x3c];
    unsigned int field_248;  /* +0x248 */
    char pad24c[0x48];
    unsigned int field_294;  /* +0x294 */
    char pad298[0x38];
    short field_2d0;         /* +0x2d0 */
    char pad2d2[0x33];
    unsigned char field_305; /* +0x305 */
    unsigned char field_306; /* +0x306 */
    char pad307[1];
    unsigned char field_308; /* +0x308 */
    unsigned char field_309; /* +0x309 */
} Entity44;

typedef struct AnimInfo44 {
    unsigned int field0;    /* +0x00 */
    unsigned int count;     /* +0x04 */
    char pad8[0x10];
    unsigned int flags;     /* +0x18 */
    char pad1c[8];
} AnimInfo44;

extern Obj44 *g_00a312e4[];
extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;
extern AnimInfo44 *g_00a2fa00;
extern int g_00a371c4;
extern int g_00a371c8;
extern int g_00a371cc;

extern short __fastcall fn_41ad00(Entity44 *self);
extern int __fastcall fn_41ae90(int dx, int dy);
extern int __fastcall fn_441530(int a, int b);
extern int __fastcall fn_44bed0(short b, short a, int c, int d);

int __fastcall t_44c730(Entity44 *self)
{
    int idx;
    int result;
    int bestDist;
    Obj44 **ptr;

    result = 0;
    bestDist = 0x989680;

    for (idx = 0; idx < 432; idx++) {
        Obj44 *cur = g_00a312e4[idx];
        if (cur != 0 && (cur->flags24 & 4) && (cur->b2c & 2) && (cur->b2c & 1)) {
            int vdist = abs((self->field_204 >> 4) - (int)cur->y);
            if (vdist < 0x8c) {
                int dx = (self->field_200 >> 8) - (int)cur->x;
                int dy = (self->field_208 >> 8) - (int)cur->z;
                int distSq = dx * dx + dy * dy;
                short s = fn_41ad00(self);
                int angle = fn_41ae90(dx, dy) << 4;
                angle = angle - 0x8000;

                if (fn_44bed0(s, (short)angle, 0x2aaa, distSq)) {
                    int zshift;

                    g_00a2d880 = -(int)cur->x;
                    g_00a2d884 = cur->y;
                    g_00a2d888 = cur->z;
                    g_00a2d890 = -(self->field_200 >> 8);
                    g_00a2d894 = (self->field_204 >> 4) - 50;
                    zshift = self->field_208 >> 8;
                    g_00a2d898 = zshift;
                    if (fn_441530(4, zshift) == 0) {
                        if (distSq < 0x4c90 && distSq < bestDist) {
                            Obj44 **p2;
                            int j;

                            bestDist = distSq;
                            for (j = 0; j < 432; j++) {
                                Obj44 *x;
                                if (idx != j) {
                                    x = g_00a312e4[j];
                                    if (x != 0) {
                                        unsigned char cl = x->b2c;
                                        if (cl & 1) {
                                            if (!(cl & 2)) {
                                                if (cur->typeId == x->typeId) {
                                                    if (x->flags24 & 0x18000) {
                                                        if ((cl & 4) == 0 || (x->flags28 & 1) == 0) {
                                                            if ((cl & 8) == 0 || (x->flags28 & 2) == 0) {
                                                                g_00a371c8 = 30;
                                                                g_00a371c4 = j;
                                                                g_00a371cc = 10;
                                                                return 0;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            {
                                AnimInfo44 *inf = &g_00a2fa00[cur->typeId];
                                int ecxv = inf->flags;
                                int eaxv = inf->count & 0xf;

                            if (ecxv & 0x88888888) {
                                if (eaxv > 0) {
                                    do {
                                        if ((ecxv & 8) && !(ecxv & 2)) {
                                            unsigned int tmp;
                                            self->field_14 = cur;
                                            self->field_2d0 = (short)((short)angle - self->field_20->p4->field40);
                                            result = 1;
                                            tmp = self->field_294;
                                            tmp &= ~0x18u;
                                            self->field_306 = 0;
                                            self->field_294 = tmp;
                                            tmp = self->field_248;
                                            tmp &= ~0x40u;
                                            tmp |= 0x80u;
                                            self->field_305 = 0x0f;
                                            self->field_309 = 0;
                                            self->field_308 = 0;
                                            self->field_248 = tmp;
                                        }
                                        ecxv >>= 4;
                                        eaxv--;
                                    } while (eaxv != 0);
                                }
                            } else {
                                unsigned int tmp;
                                tmp = self->field_294;
                                self->field_14 = cur;
                                tmp &= ~0x18u;
                                self->field_2d0 = (short)((short)angle - self->field_20->p4->field40);
                                result = 1;
                                self->field_294 = tmp;
                                tmp = self->field_248;
                                self->field_306 = 0;
                                tmp &= ~0x40u;
                                tmp |= 0x80u;
                                self->field_305 = 0x0f;
                                self->field_309 = 0;
                                self->field_308 = 0;
                                self->field_248 = tmp;
                            }
                            }
                        } else {
                            g_00a371c8 = 30;
                            g_00a371cc = 9;
                        }
                    }
                }
            }
        }
    }

    return result;
}
