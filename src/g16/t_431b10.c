/* PORT NOTES:
 * Target: PC.EXE VA 0x00431b10..0x00431fbf (TU 16, 1196 B code / 1200 B span).
 * Semantics: fire / dry-fire ammo accounting, muzzle-ray derivation from the
 * aim angles, hit-test, then spawning impact/beam objects and committing the
 * world trace globals!
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0 (fastcall default).
 * Frame: one 0x28-byte aggregate anchored at [esp+0x10] after the four saved
 * registers -- two shorts, flag, four ints, pos[3], 2 bytes alignment, out[4].
 * Verified exact match (0 differing bytes, 63 relocs).
 */

#include <stdlib.h>
#include <stdio.h>

typedef struct Object {
    unsigned char pad0[0x0c];
    int field_0c;
    int field_10;
    unsigned char pad14[0x20 - 0x14];
    void *field_20;
    unsigned char pad24[0x30 - 0x24];
    void *field_30;
    unsigned char pad34[0x54 - 0x34];
    void *field_54;
    unsigned char pad58[0x64 - 0x58];
    void *field_64;
    unsigned char pad68[0xee - 0x68];
    short field_ee[(0x248 - 0xee) / 2];
    unsigned int field_248;
    unsigned char pad24c[0x254 - 0x24c];
    int field_254;
    unsigned char pad258[0x294 - 0x258];
    unsigned int field_294;
    unsigned char pad298[0x2d2 - 0x298];
    short field_2d2;
    short field_2d4;
    unsigned char pad2d6[0x2f3 - 0x2d6];
    unsigned char b2f3;
    unsigned char pad2f4[0x30a - 0x2f4];
    unsigned char b30a;
    unsigned char b30b;
} Object;

typedef struct Locals {
    short out1;
    short out2;
    int flag;
    int t18;
    int stepX;
    int stepY;
    int stepZ;
    short pos[3];
    short align;
    short out[4];
} Locals;

extern unsigned int *g_004b5c58;
extern int g_004c6560;
extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;
extern short g_00a2d8a0;
extern short g_00a2d8a4;
extern short g_00a2d8a8;
extern unsigned char g_00a69008;
extern unsigned char g_00a6900c[];
extern short g_00a68fc2;
extern Object *g_00a371f4;
extern int g_00a371ec;
extern short g_00a371f0;
extern short g_00a3720c;
extern short g_00a37214;
extern short g_00a3723e;
extern int g_00a37248;
extern Object *g_00a3724c;
extern short g_00a37c5c[];
extern short g_00a37c9a[];

extern void __fastcall fn_40c460(void *src, short *dst);
extern void __fastcall fn_40cf80(Object *self, int idx);
extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern int fn_418d80(void);
extern void __fastcall fn_41ad30(Object *self, short *out1, short *out2);
extern void * __fastcall fn_424b60(void *ecx, int edx, int a1, int a2);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern void __fastcall fn_431150(Object *self, Object *target, short p1, short p2);
extern void __fastcall fn_4311d0(Object *self, Object *target, short p1, short p2);
extern int __fastcall fn_431230(Object *self, int edx, int a1, int a2, short *pos, short *out);
extern void __fastcall fn_431500(Object *self, int edx, int a, short *pos, short *out);
extern int __fastcall fn_441530(int x);

void __fastcall t_431b10(Object *self, int fire)
{
    Locals l;
    short scale;
    short result;
    int p0, p1, p2;

    if (fire != 0) {
        short w = g_00a68fc2;
        int a = (int)w;
        unsigned char ammo;

        if (((short *)g_004b5c58)[0x25 - a] == 0 && g_00a6900c[0 - a] == 0) {
            self->b30b = 0x7f;
            self->b30a = 0x2a;
            return;
        }
        ammo = g_00a6900c[0 - a];
        if (!ammo) {
            return;
        }
        if ((g_004b5c58[0] & 0x01000000) == 0) {
            if (w != 3) {
                g_00a6900c[0 - a] = ammo - 1;
            } else {
                ((short *)g_004b5c58)[0x22]--;
            }
        }
    } else {
        if (g_00a69008 == 0) {
            return;
        }
        if ((g_004b5c58[0] & 0x01000000) == 0) {
            g_00a69008--;
        }
        fn_42e740((int)g_00a37c9a[abs(fn_418d80()) % 3], 0x2666, 0, (int)self);
    }

    if (self->field_294 & 0x200) {
        fn_40cf80(self, (int)g_00a37c5c[(int)g_00a68fc2] - 1);
    }
    if (g_00a68fc2 != 1) {
        g_00a3724c = 0;
    }
    g_00a371f4 = 0;

    if (self->field_54 != 0) {
        fn_40c460(self->field_54, l.pos);
    } else if (self->field_64 != 0) {
        fn_40c460(self->field_64, l.pos);
    } else {
        fn_40c460(self->field_30, l.pos);
    }

    fn_41ad30(self, &l.out2, &l.out1);

    {
        int numX = ((int)fn_40d010(l.out2) * 3050) >> 14;
        int numZ = ((int)fn_40cff0(l.out2) * 3050) >> 14;

        int ty = (int)fn_40cff0(l.out1);
        l.t18 = ty;
        if (ty != 0) {
            l.t18 = ((int)fn_40d010(l.out1) * 3050) / (int)fn_40cff0(l.out1);
            ty = l.t18;
        }
        l.pos[0] += numX / 32;
        l.stepX = numX / 32;
        l.pos[1] -= ty / 32;
        l.stepY = ty / 32;
        l.pos[2] -= numZ / 32;
        l.stepZ = numZ / 32;

        {
            int ws = (int)g_00a68fc2;
            scale = ws ? (ws == 3 ? 25 : 10) : 20;
        }

        {
            int k;
            self->field_2d4 = 0;
            self->field_248 &= 0xFFFFFCFF;
            self->field_2d2 = 0;
            self->field_0c = 0;
            self->field_10 = 0;
            k = *(unsigned char *)((char *)*(void **)((char *)self->field_20 + 4) + 0x46);
            {
                short *p = &self->field_ee[k];
                p[0] &= ~2;
            }
        }

        if (g_00a68fc2 != 1) {
            fn_431500(self, scale, 0x790000, l.pos, l.out);
        }
        result = (short)fn_431230(self, 0, scale, 0x790000, l.pos, l.out);

        l.flag = 0;
        if (g_00a3724c != 0) {
            if (g_00a371f4 == 0 || g_00a37248 < g_00a371ec + 50) {
                l.flag = 1;
                if (g_00a68fc2 != 3) {
                    fn_424b60(0, 24, (int)((unsigned char *)g_004c6560)[0x2f3] + 1, (int)self->b2f3);
                    fn_431150(self, g_00a3724c, g_00a371f0, g_00a3720c);
                }
            }
        }

        if (g_00a371f4 != 0) {
            if (g_00a3724c == 0 || g_00a371ec < g_00a37248 + 50) {
                if ((short)l.flag == 0 && g_00a68fc2 != 3) {
                    fn_424b60(result ? l.out : 0, 24, 0, (int)self->b2f3);
                }
                l.flag = 1;
                fn_4311d0(self, g_00a371f4, g_00a3723e, g_00a37214);
            }
        }

        if (g_00a68fc2 == 3) {
            fn_424b60(0, 0x2e, 0, ((int)self->b2f3 << 16) | 0xa09);
            return;
        }
        if ((short)l.flag != 0) {
            return;
        }

        {
            p0 = l.pos[0];
            p1 = l.pos[1];
            p2 = l.pos[2];
            g_00a2d890 = p0;
            g_00a2d898 = p2;
            g_00a2d880 = p0 - numX - l.stepX;
            g_00a2d884 = l.t18 + p1 + l.stepY;
            g_00a2d894 = p1;
            g_00a2d888 = numZ + p2 + l.stepZ;

            if (fn_441530(7) != 0) {
                l.out[0] = g_00a2d8a0;
                l.out[1] = g_00a2d8a4;
                l.out[2] = g_00a2d8a8;
                l.out[3] = 1;
                fn_424b60(l.out, 0x16, self->field_254, ((int)l.out1 << 16) | (int)l.out2);
                fn_424b60(l.out, 24, 0, (int)self->b2f3);
                return;
            }
            fn_424b60(0, 24, 0, (int)self->b2f3);
        }
    }
}
