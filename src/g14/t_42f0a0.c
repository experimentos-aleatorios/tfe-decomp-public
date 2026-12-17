/* PORT NOTES */
#include <stdlib.h>
typedef struct Obj44bc20 {
    unsigned char pad0[0x200];
    int field200;
    int field204;
    int field208;
    unsigned char pad20c[0x3c];
    unsigned int flags248;
    unsigned int flags24c;
    unsigned int flags250;
    unsigned char pad254[0x40];
    unsigned int flags294;
    unsigned char pad298[0x1e];
    short field2b6;
    unsigned char pad2b8[0x08];
    short field2c0;
    unsigned char pad2c2[0x30];
    unsigned char id2f2;
} Obj44bc20;

extern int g_004c651c;
extern Obj44bc20 *g_00a2d660[];

extern int __fastcall fn_41ad00(void *owner);
extern int __fastcall fn_41ae40(int x);
extern int __fastcall fn_41ae90(int dx, int dy);
extern int __fastcall fn_44bed0(short b, short a, int c, int d);

Obj44bc20 *__fastcall t_42f0a0(Obj44bc20 *self, int *pDist, int mode, int start,
                               int *pNext)
{
    Obj44bc20 *found;
    int bestDist;
    int next;
    int stamp;
    int i;

    found = 0;
    bestDist = 0x7fffffff;
    stamp = fn_41ad00(self);
    i = start;
    if (i < g_004c651c) {
        Obj44bc20 **pp;
        pp = &g_00a2d660[i];
        do {
            Obj44bc20 *cand;
            int dist;
            int dx;
            int dz;
            int ang;

            cand = *pp;
            if (cand != self) {
                if ((cand->flags248 & 0x32780000u) == 0) {
                    if ((cand->flags24c & 0x21000000u) == 0) {
                        if ((cand->flags250 & 0x3000u) == 0) {
                            if ((cand->flags294 & 0x40000000u) == 0) {
                                if (cand->id2f2 != 0x28) {
                                    if (abs((int)self->field2b6 - (int)cand->field2b6) <= (int)self->field2c0) {
                                        dx = (self->field200 - cand->field200) >> 8;
                                        dz = (self->field208 - cand->field208) >> 8;
                                        dist = dx * dx + dz * dz;
                                        if (mode != 0) {
                                            ang = fn_41ae90(dx, dz) - 0x800;
                                            ang = ang << 4;
                                            if (fn_44bed0((short)stamp, (short)ang, mode, dist) == 0)
                                                goto skip_cand;
                                        }
                                        {
                                            int dy;
                                            int a2;
                                            dy = (self->field204 - cand->field204) >> 4;
                                            a2 = fn_41ae90(fn_41ae40(dist), dy) - 0x400;
                                            if (fn_44bed0(0, a2 << 4, 0x2000, dist) != 0) {
                                                if (dist < bestDist) {
                                                    found = cand;
                                                    bestDist = dist;
                                                    next = i + 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
skip_cand:
            i++;
            pp++;
        } while (i < g_004c651c);
    }

    *pDist = bestDist;
    *pNext = next;
    return found;
}
