/*
 * probes/r_45ae00/cand.c -- Clean C reconstruction of 0x0045ae00
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ae00..0x0045ae30 (43 B code / 48 B span).
 * - Semantics: Two adjacent tiny functions. t_45ae00 checks ctx->field1c==0x10
 *   and ctx->field4==0x280; if so sets g_00546ad0 = 1. t_45ae20 sets
 *   g_00510564 = 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 under wibo 1.2.0.
 * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */

typedef struct Ctx {
    unsigned char pad0[4];
    int field4;
    unsigned char pad8[20];
    int field1c;
} Ctx;

extern int g_00546ad0;
extern int g_00510564;

#pragma code_seg(".text")

void __fastcall t_45ae00(Ctx *ctx)
{
    if (ctx->field1c == 0x10 && ctx->field4 == 0x280) {
        g_00546ad0 = 1;
    }
}

void t_45ae20(void)
{
    g_00510564 = 1;
}
