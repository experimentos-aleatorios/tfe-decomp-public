#include <stdio.h>
/* PORT NOTES:
 * Target: PC.EXE VA 0x0041ee40..0x0041f0cf (TU 12, GAME)
 * Semantics: Nested loop over actor pointer table g_00a30b5c[0..40].
 * For each valid pair, checks proximity and sets collision flags / triggers actions.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 */
#include <stdlib.h>

typedef struct Actor {
    unsigned char pad_000[0x200];
    int x;
    unsigned char pad_204[0x04];
    int y;
    unsigned char pad_20c[0x3c];
    unsigned int flags;
    unsigned char pad_24c[0x04];
    unsigned int flags_250;
    unsigned char pad_254[0x40];
    unsigned int flags_294;
    unsigned char pad_298[0x1e];
    short value_2b6;
    unsigned char pad_2b8[0x0a];
    short value_2c2;
    unsigned char pad_2c4[0x31];
    unsigned char state_2f5;
    unsigned char pad_2f6[0x05];
    unsigned char radius_2fb;
    unsigned char pad_2fc[0x09];
    unsigned char kind_305;
    unsigned char pad_306[0xfb];
} Actor;

extern Actor *g_00a30b5c[];

extern void __fastcall fn_42f560(Actor *actor, int value, int mode);
extern void __fastcall fn_430790(Actor *actor, int a, int b, int c, int d);

void t_41ee40(void)
{
    int sy;
    int range;
    int sx;
    Actor *other;
    Actor *self;
    int j;
    int i;

    for (i = 0; i < 41; i++) {
        self = g_00a30b5c[i];
        if (!self) continue;
        self->flags_250 &= 0xFF7FFFFFu;
        if (self->flags_250 & 0x13000) continue;
        if (self->flags & 0x12000000) continue;
        if ((self->flags_294 & 0x40000000) && self->value_2c2 <= 0) continue;

        sx = self->x;
        range = (unsigned char)self->radius_2fb;
        sy = self->y;
        sx >>= 8;
        sy >>= 8;

        for (j = 0; j < 41; j++) {
            other = g_00a30b5c[j];
            if (!other) continue;
            if (other->flags_250 & 0x13000) continue;
            if (other->flags & 0x12000000) continue;
            if ((other->flags_294 & 0x40000000) && other->value_2c2 <= 0) continue;
            if (other == self) continue;
            if ((self->flags & 1) && (other->flags & 0x80000000u)) continue;
            if (abs((int)self->value_2b6 - (int)other->value_2b6) > 200) continue;
            {
                int ox;
                int rsum;
                int dy;
                int oy;

                ox = other->x >> 8;
                oy = other->y >> 8;
                rsum = range + (unsigned char)other->radius_2fb;
                if (abs(sx - ox) < rsum) {
                    dy = sy - oy;
                    if (abs(dy) < rsum) {
                        if ((sx - ox) * (sx - ox) + dy * dy < rsum * rsum) {
                            self->flags_250 |= 0x800000;
                            other->flags_250 |= 0x800000;

                            if (!(self->flags & 1) && !(self->flags & 0x20000000) && !(other->flags & 0x12080000)) {
                                unsigned char k = self->kind_305;
                                if (k == 0x11) {
                                    fn_42f560(self, 0x12, 0x80000);
                                } else if (k != 0x10 && k != 0x12) {
                                    self->state_2f5 = 8;
                                    fn_430790(self, 0, 0, 0x25, 0);
                                }
                            }

                            if (!(other->flags & 1) && !(other->flags & 0x20000000) && !(self->flags & 0x12080000)) {
                                unsigned char k = other->kind_305;
                                if (k == 0x11) {
                                    fn_42f560(other, 0x12, 0x80000);
                                } else if (k != 0x10 && k != 0x12) {
                                    other->state_2f5 = 8;
                                    fn_430790(other, 0, 0, 0x25, 0);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
