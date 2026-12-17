/*
 * probes/r_422ef0/cand.c -- Clean C reconstruction of 0x00422ef0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422ef0 (131 B code / 144 B span, GAME/TU 12).
 * - Semantics: Initializes an output struct from a source vec3-short, a global
 *   context pointer, and a stack arg when the global context is non-null.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Src {
    short x;
    short y;
    short z;
} Src;

typedef struct Ctx {
    char pad0[4];
    void *field_04;
} Ctx;

typedef struct Out {
    short field_00;
    short pad02;
    short field_04;
    short field_06;
    char pad08[8];
    Ctx *ctx;
    short field_14;
    short field_16;
    short field_18;
    char pad1a[18];
    short field_2c;
    short field_2e;
    short field_30;
    char pad32[4];
    short field_36;
    short field_38;
    char pad3a[2];
    short field_3c;
    char pad3e[2];
    int field_40;
    int field_44;
} Out;

extern Ctx *g_00a31a00;
extern void __fastcall fn_438820(void);
extern int __fastcall fn_418dd0(void);
extern short __fastcall fn_44f5c0(void *obj);

void __fastcall t_422ef0(Src *src, Out *out, int arg)
{
    out->ctx = g_00a31a00;
    if (g_00a31a00 != 0) {
        fn_438820();
        out->field_00 = 1;
        out->field_14 = src->x;
        out->field_16 = src->y;
        out->field_18 = src->z;
        out->field_44 = arg;
        out->field_30 = 0x100;
        out->field_2e = 0x100;
        out->field_2c = 0x100;
        out->field_3c = 0;
        out->field_40 = 0;
        out->field_38 = 0;
        out->field_04 = 0;
        out->field_06 = (short)(fn_418dd0() & 1);
        out->field_36 = fn_44f5c0(out->ctx->field_04);
    }
}
