/*
 * src/game/t_47bd60.c -- Clean C reconstruction of 0x0047bd60 (10 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047bd60..0x0047bd6a (TU 45).
 * - Semantics: one-argument forwarding thunk.  The incoming __fastcall argument
 *   (ECX) is pushed as the single stack argument of the __cdecl helper at
 *   0x0045b3c0; the thunk restores the stack after the helper returns.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py RESULT: PASS (built=16, target_code=10,
 *   differing=0, relocs=1); lawcheck --strict-code CLEAN; verify.py --plant
 *   PLANT OK.
 */

typedef struct GameContext GameContext;

extern void __cdecl fn_45b3c0(GameContext *ctx);

void __fastcall t_47bd60(GameContext *ctx)
{
    fn_45b3c0(ctx);
}
