/*
 * src/g13/t_428ed0.c -- Clean C reconstruction of 0x00428ed0 (755 B code / 768 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00428ed0..0x004291D0 (TU 13, GAME).
 * - Semantics: Spawns up to 3 effect objects around self via fn_424b60,
 *   rotating spawn velocity offsets by an angle derived from self/embedding
 *   positions via fn_458650 / fn_458780, tests world collision via fn_441530,
 *   and decrements the emitter counter self->f3e.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>

typedef struct Ctx {
    char pad00[0x30];
    int arr30[1];
    char pad34[0x2be];
    unsigned char byte2f2;
    char pad2f3[0x17];
    unsigned char byte30a;
    unsigned char byte30b;
} Ctx;

typedef struct Emb {
    char pad00[0x0c];
    short w0c;
    short w0e;
    short w10;
    char pad12[0x06];
    short w18;
} Emb;

typedef struct S {
    short f00;
    short f02;
    short f04;
    short f06;
    Ctx *ctx;
    Emb *emb;
    char pad10[0x04];
    short f14;
    short f16;
    short f18;
    char pad1a[0x0a];
    short f24;
    short f26;
    short f28;
    short f2a;
    short f2c;
    short f2e;
    short f30;
    char pad32[0x04];
    short f36;
    short f38;
    char pad3a[0x02];
    short f3c;
    short f3e;
    int f40;
    int f44;
} S;

extern void __fastcall fn_40c460(int arg, short *dst);
extern int __fastcall fn_418dd0(void);
extern int __fastcall fn_41ae90(int dx, int dy);
extern S *__fastcall fn_424b60(void *obj, int type, int a, int b);
extern int __fastcall fn_441530(int flags);
extern void __fastcall fn_458650(const short *angles, short *out);
extern void __fastcall fn_458780(const short *mat, const short *vec, int *out);

extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;
extern unsigned short g_00a365f2;

void __fastcall t_428ed0(S *self)
{
    short t36;
    S *obj;
    Ctx *ctx;
    Emb *emb;
    short *pos;
    int angle;
    int v0, n, divisor;
    unsigned int i;
    short vec[3];
    int out[4];
    int mat[8];
    int f04, f06;

    ctx = self->ctx;
    emb = self->emb;
    f04 = self->f04;
    f06 = self->f06;
    if (self->f3e == 0)
        return;

    if (ctx != 0) {
        fn_40c460(ctx->arr30[f04], &self->f14);
        fn_40c460(ctx->arr30[f06], &self->f24);
        if (self->ctx->byte2f2 <= 3) {
            self->ctx->byte30a = 0x42;
            self->ctx->byte30b = 0x7f;
        }
        v0 = 0;
        {
            int dy = self->f18 - self->f28;
            int dx = self->f14 - self->f24;
            angle = fn_41ae90(dx, dy) << 4;
        }
    } else {
        self->f14 = -emb->w0c;
        self->f16 = emb->w0e;
        self->f18 = emb->w10;
        v0 = f04;
        angle = emb->w18;
    }

    pos = &self->f14;
    i = 0;
    do {
        obj = fn_424b60(pos, 10, 0, 0);
        if (obj != 0) {
            obj->ctx = self->ctx;
            obj->emb = self->emb;
            obj->f40 = self->f2a;
            t36 = self->f36;
            obj->f36 = t36;
            if (t36 != g_00a365f2 && ctx != 0) {
                obj->f3e = 0x10;
                obj->f2c = 200;
                obj->f2e = 200;
                obj->f30 = 200;
                n = i + 0x200;
                divisor = (fn_418dd0() & 7) + obj->f3e;
                obj->f44 = 0x800202;
            } else {
                obj->f3e = 0x0d;
                obj->f2c = 0x80;
                obj->f2e = 0x80;
                obj->f30 = 0x80;
                n = i + self->f06;
                divisor = fn_418dd0() & 7;
                obj->f44 = 0x202020;
                divisor += obj->f3e;
            }
            if (ctx != 0) {
                vec[0] = 0;
                vec[1] = (short)((angle >> 4) - 0x400);
            } else {
                vec[0] = (short)v0;
                vec[1] = (short)((angle >> 4) + 0x400);
            }
            vec[2] = 0;
            fn_458650(vec, (short *)mat);
            mat[5] = mat[6] = mat[7] = 0;
            obj->f24 = n;
            obj->f26 = 0;
            obj->f28 = 0;
            fn_458780((short *)mat, &obj->f24, out);
            obj->f24 = (short)(out[0] / divisor);
            obj->f26 = (short)(out[1] / divisor);
            obj->f28 = (short)(out[2] / divisor);
            g_00a2d880 = obj->f14;
            g_00a2d884 = obj->f16;
            g_00a2d888 = obj->f18;
            obj->f14 += obj->f24;
            obj->f16 += obj->f26;
            obj->f18 += obj->f28;
            if (ctx != 0) {
                g_00a2d890 = obj->f14;
                g_00a2d894 = obj->f16;
                g_00a2d898 = obj->f18;
                if (fn_441530(8)) {
                    obj->f14 = (short)g_00a2d880;
                    obj->f16 = (short)g_00a2d884;
                    obj->f18 = (short)g_00a2d888;
                }
            }
            obj->f38 = 0;
            obj->f04 = 0;
            obj->f06 = self->f3e;
        } else {
            self->f3c--;
        }
        i += 0x10;
    } while ((int)i < 0x30);
    self->f3e--;
}
