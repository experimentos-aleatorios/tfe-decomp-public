/*
 * probes/r_459e80/cand.c -- Reconstruction of PC.EXE 0x00459e80 (TU 26, GAME)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459e80..0x00459e8c (12 B code + 4 B nop align).
 * - Semantics: __fastcall thunk. Spills its first argument (outp) to the stack,
 *   which becomes the third (stack) argument of fn_464360; forwards edx unchanged;
 *   sets ecx to the global object at 0x005ea388. fn_464360 (fastcall) cleans the
 *   stack argument, so no epilogue pop is needed.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 */

typedef struct Ctx464360 {
    unsigned char pad0[0x3B8];
    int counter_3B8;
    unsigned char pad3BC[0xC];
    int flag_3C8;
} Ctx464360;

extern char g_005ea388[];
extern int __fastcall fn_464360(Ctx464360 *ctx, void *edx_unused, int *outp);

int __fastcall t_459e80(int *outp, void *edx_unused)
{
    return fn_464360((Ctx464360 *)g_005ea388, edx_unused, outp);
}