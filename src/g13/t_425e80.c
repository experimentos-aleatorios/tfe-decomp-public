/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00425e80..0x00425f50 (TU 13, 197 B code / 208 B span).
 * - Semantics: Advances particle phase counter by 0x666, spawns child on crossing 0x4b4,
 *   modulates scale via fn_40d010, and submits transform via fn_425720.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stdlib.h>

typedef struct T {
    short f00;
    unsigned char pad02[2];
    short f04;
    short f06;
    unsigned char pad08[0x14];
    short f1c;
    short f1e;
    short f20;
    unsigned char pad22[0xa];
    short f2c;
    short f2e;
    short f30;
    unsigned char pad32[4];
    short f36;
    short f38;
    unsigned char pad3a[2];
    short f3c;
    unsigned char pad3e[2];
    int f40;
    int f44;
} T;

extern int g_00a2d7ec;
extern short __fastcall fn_40d010(int x);
extern void * __fastcall fn_424b60(void *a, int b, int c, int d);
extern void __fastcall fn_425720(T *self, int a2, int a3, int a4);

void __fastcall t_425e80(T *self)
{
    int v = self->f40;
    int oldshift = v >> 4;
    short *r;

    v += 0x666;
    self->f40 = v;
    if (v >= 0x8000) {
        self->f00 = 0;
        return;
    }

    {
        int newshift = v >> 4;

        if (oldshift <= 0x4b4 && newshift >= 0x4b4 && self->f38 != 0) {
            r = (short *)fn_424b60((char *)self + 0x14, 4, self->f44, 0);
            if (r) {
                r[2] <<= 1;
                r[3] >>= 1;
            }
        }

        {
            int aval = (int)self->f04 * abs((int)fn_40d010(newshift << 4));
            short cxv;

            self->f20 = 0x800;
            self->f3c += self->f06;
            cxv = self->f3c;
            aval >>= 14;
            aval += 0x100;
            self->f2c = (short)aval;
            {
                short tmp = (short)(cxv + 0x100);
                self->f30 = tmp;
                self->f2e = tmp;
            }
        }

        self->f1c = 0x400;
        self->f1e = 0x400;

        fn_425720(self, g_00a2d7ec, self->f44, 1);
    }
}
