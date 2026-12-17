/*
 * probes/r_4319c0/READABLE.c -- Clean C reconstruction of 0x004319c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004319c0..0x00431b0f (TU 16, 335 B code / 336 B span).
 * - Semantics: Early-outs unless `(self->field_248 & 0x12080000) == 0` and
 *   `g_00a68fc2 == 1`. Clears `g_00a371f4` and `g_00a3724c`, reads 3-short
 *   origin from `field_54` / `field_64` / `field_30` via fn_40c460, fetches
 *   `(out1, out2)` angles via fn_41ad30, offsets `pos[0..2]` by fixed-point
 *   ray step (scale 3050, `/ 32`) using sin/cos helpers fn_40d010 / fn_40cff0,
 *   calls fn_431500(self, 10, 0x790000, pos, out), and if `g_00a3724c != 0`
 *   sets bit `0x80000` in `g_00a3724c->field_24c`.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 336/336 B (335 B code + 1 B align), 0 differing bytes,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Object {
    unsigned char pad0[0x30];
    void *field_30;
    unsigned char pad34[0x54 - 0x34];
    void *field_54;
    unsigned char pad58[0x64 - 0x58];
    void *field_64;
    unsigned char pad68[0x248 - 0x68];
    unsigned int field_248;
    unsigned int field_24c;
} Object;

extern short g_00a68fc2;
extern Object *g_00a371f4;
extern Object *g_00a3724c;

extern void __fastcall fn_40c460(void *src, short *dst);
extern void __fastcall fn_41ad30(Object *self, short *out1, short *out2);
extern short __fastcall fn_40d010(int x);
extern short __fastcall fn_40cff0(int x);
extern void __fastcall fn_431500(Object *self, int a, int b, short *pos, int *out);

void __fastcall t_4319c0(Object *self)
{
    short out2;
    short out1;
    short pos[3];
    int out[2];
    int dx;
    int dz;
    int dy;

    if (self->field_248 & 0x12080000) {
        return;
    }
    if (g_00a68fc2 != 1) {
        return;
    }

    g_00a371f4 = 0;
    g_00a3724c = 0;

    if (self->field_54 != 0) {
        fn_40c460(self->field_54, pos);
    } else if (self->field_64 != 0) {
        fn_40c460(self->field_64, pos);
    } else {
        fn_40c460(self->field_30, pos);
    }

    fn_41ad30(self, &out1, &out2);

    dx = ((int)fn_40d010(out1) * 3050) >> 14;
    dz = ((int)fn_40cff0(out1) * 3050) >> 14;

    dy = (int)fn_40cff0(out2);
    if (dy != 0) {
        dy = ((int)fn_40d010(out2) * 3050) / (int)fn_40cff0(out2);
    }

    pos[0] += (short)(dx / 32);
    pos[1] -= (short)(dy / 32);
    pos[2] -= (short)(dz / 32);

    fn_431500(self, 10, 0x790000, pos, out);

    if (g_00a3724c != 0) {
        g_00a3724c->field_24c |= 0x80000;
    }
}
