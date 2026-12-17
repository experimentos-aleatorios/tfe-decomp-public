/*
 * probes/r_464360/READABLE.c -- Clean C reconstruction of 0x00464360 (56 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464360 (TU 28, GAME region).
 * - Semantics: Resets an internal counter at ctx+0x3B8. If flag at ctx+0x3C8 is zero,
 *   returns 0. Otherwise stores 0 to *outp, increments the counter, and returns 1.
 * - Calling convention: __fastcall; ECX=this-like context, stack arg is outp (ret $0x4).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (64/64 B span, differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Ctx464360 {
    unsigned char pad0[0x3B8];
    int counter_3B8;
    unsigned char pad3BC[0xC];
    int flag_3C8;
} Ctx464360;

int __fastcall t_464360(Ctx464360 *ctx, void *edx_unused, int *outp)
{
    ctx->counter_3B8 = 0;
    if (ctx->flag_3C8 == 0) {
        return 0;
    }
    *outp = 0;
    ctx->counter_3B8 = ctx->counter_3B8 + 1;
    return 1;
}
