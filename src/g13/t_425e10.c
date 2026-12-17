/*
 * src/game/t_425e10.c -- Clean C reconstruction of 0x00425e10 (108 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00425e10 (GAME / TU 13); one direct caller.
 * - Semantics: advances a phase field by 0x30; when it wraps past 0x400 the
 *   object is disabled (word at offset 0 cleared). Otherwise a table lookup
 *   indexed by (phase * 15)/1024 supplies a value stored at offset 0x36,
 *   several polygon primitive fields are initialized, and the draw helper
 *   0x00425720 is called with (self, g_00a2d814, self->f44, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct T {
    short f00;
    unsigned char pad02[0x1a];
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
    unsigned char pad3a[6];
    int f40;
    int f44;
} T;

extern short g_00a31ab0[];
extern int g_00a2d814;
extern void __fastcall fn_425720(T *a, int b, int c, int d);

void __fastcall t_425e10(T *self)
{
    int v;
    int idx;
    short ax;

    v = self->f40 + 0x30;
    self->f40 = v;
    if (v >= 0x400) {
        self->f00 = 0;
        return;
    }
    idx = (v * 15) / 1024;
    self->f36 = g_00a31ab0[idx];
    self->f1c = 0x400;
    ax = self->f38;
    ax = ax + (short)self->f40;
    self->f1e = 0x400;
    self->f20 = 0x800;
    self->f2c = ax;
    self->f2e = ax;
    self->f30 = ax;
    fn_425720(self, g_00a2d814, self->f44, 0);
}
