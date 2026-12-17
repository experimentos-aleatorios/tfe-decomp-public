/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00428a00..0x00428e20 (1054 B code / 1056 B span, TU 13, GAME).
 * __fastcall(Ent *self); frame 0x24; callee-saved ebx/ebp/esi/edi.
 * Homing update: validates the current target entity, steers yaw/pitch toward
 * it with 12-bit angles, integrates motion from the angle sines/cosines, and
 * spawns/links a chained child entity when the life counter wraps.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /c).
 */
/* EXTRA_FLAGS: /nologo /Gr /O2 /TP /c */
#include <stdlib.h>
#pragma intrinsic(abs)

/* 0x48-byte entity record (world table g_00a366ac stride 0x48). */
typedef struct Ent {
    short f00;
    short f02;
    short f04;
    short f06;
    int   f08;
    int   f0c;
    int   f10;
    short f14;
    short f16;
    short f18;
    short f1a;
    short f1c;
    short f1e;
    short f20;
    short f22;
    short f24;
    short f26;
    short f28;
    short f2a;
    short f2c;
    short f2e;
    short f30;
    short f32;
    short f34;
    short f36;
    short f38;
    short f3a;
    short f3c;
    short f3e;
    int   f40;
    int   f44;
} Ent;

/* Extended object view used by the scan result and the target table. */
typedef struct BigObj {
    unsigned char pad0[0x200];
    int f200;
    int f204;
    int f208;
    unsigned char pad20c[0x3c];
    unsigned int f248;
    unsigned char pad24c[0xa7];
    unsigned char f2f3;
} BigObj;

extern "C" {
extern int g_00a2d7ec;
extern BigObj *g_00a30b58[];
extern Ent *g_00a366ac;

extern void __fastcall fn_425720(Ent *self, int a2, int a3, int a4);
extern BigObj *__fastcall fn_42f250(short *pos, int a2, int *buf,
                                   short a3, int a4);
extern int __fastcall fn_44dca0(int a, int b, int c, int d);
extern int __fastcall fn_41f480(void *self);
extern int __fastcall fn_41ae40(int x);
extern int __fastcall fn_41ae90(int dx, int dy);
extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern Ent *__fastcall fn_424b60(void *obj, int type, int a, int b);
}

extern "C" void __fastcall t_428a00(Ent *self)
{
    int buf[6];
    int pitch;
    BigObj *tgt;
    int ang;
    short *pos;

    fn_425720(self, g_00a2d7ec, 0x808080, 0);

    if (self->f3c == 0) {
        short angle = 0xfc00 - self->f1e;
        short c = (angle * 16) & 0xfff0;
        BigObj *res;

        buf[0] = 4;
        buf[3] = 0x50;
        buf[5] = -1;
        pos = &self->f14;
        res = fn_42f250(pos, self->f08, buf, c, 0x2000);
        if (res != 0) {
            short d;
            int cx, cy, cz;

            self->f3c = res->f2f3 + 1;
            cx = (res->f200 >> 8) + pos[0];
            cy = self->f16 + (res->f204 >> 4);
            cz = self->f18 - (res->f208 >> 8);
            d = (short)fn_41ae40(cx * cx + cz * cz);
            self->f3a = d;
            self->f38 = (short)fn_41ae40(d * d + cy * cy);
        }
    }

    pitch = self->f20;
    ang = (self->f1e - 0x800) & 0xfff;
    if (self->f3c != 0)
        tgt = g_00a30b58[self->f3c];
    else
        tgt = 0;

    fn_44dca0(self->f08, 0, (int)self, 0x18);

    if (tgt != 0) {
        if (tgt->f248 & 0x780000 || !(tgt->f248 & 0x40000)) {
            self->f3c = 0;
        } else if (fn_41f480(tgt) != 0) {
            int tx, tz, a1, r1, diff, ty;

            tx = self->f14 + (tgt->f200 >> 8);
            tz = self->f18 - (tgt->f208 >> 8);
            a1 = (fn_41ae90(tx, tz) - 0x400) & 0xfff;
            r1 = fn_41ae40(tx * tx + tz * tz);
            diff = (a1 - ang) & 0xfff;
            if (diff <= -0x800)
                diff += 0x1000;
            else if (diff >= 0x7ff)
                diff -= 0x1000;
            if (self->f3a != 0)
                ang += (self->f3a - r1) * diff / self->f3a;
            self->f1e = (short)((ang - 0x800) & 0xfff);

            {
                ty = self->f16 - (tgt->f204 >> 4);

                diff = fn_41ae90(r1, ty) - 0x400;
                a1 = fn_41ae40(r1 * r1 + ty * ty);
                diff = (diff - pitch) & 0xfff;
                if (diff <= -0x800)
                    diff += 0x1000;
                else if (diff >= 0x7ff)
                    diff -= 0x1000;
                pitch += (self->f38 - a1) * diff / self->f38;
                self->f20 = pitch;
                if (a1 < 0x80 && self->f40 != 0)
                    self->f40 -= (self->f40 + 1) / 2;
            }
        }
    }

    self->f04 += 0x14;
    self->f06 += 0x14;
    if (self->f04 > self->f40)
        self->f04 = self->f40;
    if (self->f06 > self->f40)
        self->f06 = self->f40;

    self->f24 = (short)((fn_40cff0(ang << 4) * abs(self->f04)) >> 14);
    self->f28 = (short)((fn_40d010(ang << 4) * abs(self->f04)) >> 14);
    self->f26 = (short)((fn_40d010(self->f20 << 4) * abs(self->f06)) >> 14);

    self->f14 -= self->f24;
    self->f18 += self->f28;
    self->f16 += self->f26;

    if ((self->f3e & 3) == 0) {
        Ent *sp;
        int i;

        if ((i = self->f34) != 0) {
            Ent *node = self;

            do {
                node = &g_00a366ac[node->f22];
            } while (--i);

            sp = fn_424b60((char *)node + 0x14, 0x0d, self->f44, 0);
            if (sp != 0) {
                node->f22 = sp->f2a;
                sp->f1a = node->f2a;
                sp->f44 = (node->f44 >> 1) & 0x7f;
                sp->f44 |= (node->f44 >> 1) & 0x7f00;
                sp->f04 = node->f06;
                sp->f06 = sp->f04 - 1;
                if (sp->f04 < 1)
                    sp->f04 = 1;
                if (sp->f06 < 1)
                    sp->f06 = 1;
                self->f34++;
                self->f3e--;
                return;
            }
        } else {
            sp = fn_424b60((char *)self + 0x14, 0x0d, self->f44, 0);
            if (sp != 0) {
                self->f22 = sp->f2a;
                sp->f1a = self->f2a;
                sp->f44 = 0x8064;
                sp->f04 = 7;
                sp->f06 = 6;
                self->f34 = 1;
            }
        }
    }
    self->f3e--;
}
