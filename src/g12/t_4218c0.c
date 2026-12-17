/*
 * probes/r_4218c0/READABLE.c -- Clean C reconstruction of 0x004218c0 (57 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004218c0..0x004218ff (TU 12, GAME); fastcall receiver in ECX.
 * - Semantics: If the receiver's referenced inner object has a clear flag at +0x4a,
 *   return 0. Otherwise call fn_4201e0(0xff), read the receiver byte at +0x2f2,
 *   use that index shifted left by 4 into g_00a362d8, and return whether the
 *   signed call result is less than the unsigned threshold byte.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: built=64 target_code=57 target_span=64, differing=0;
 *   lawcheck --strict-code CLEAN; verify.py --plant PLANT OK.
 */
typedef struct Inner {
    unsigned char pad[0x4a];
    unsigned char flag;
} Inner;

typedef struct Outer {
    unsigned char pad0[0x2c];
    Inner *inner;
    unsigned char pad1[0x2f2 - 0x30];
    unsigned char idx;
} Outer;

extern int __fastcall fn_4201e0(int a);
extern unsigned char g_00a362d8[];

int __fastcall t_4218c0(Outer *self)
{
    int v;
    unsigned char t;

    if (!self->inner->flag)
        return 0;

    v = fn_4201e0(0xff);
    t = g_00a362d8[self->idx << 4];
    return v < (int)t;
}
