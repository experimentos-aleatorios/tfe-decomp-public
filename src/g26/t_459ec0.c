/*
 * probes/r_459ec0/READABLE.c -- Clean C reconstruction of 0x00459ec0 (12 B code + 4 B nop pad = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459ec0..0x00459ecc (GAME region / TU 26, 3 direct callers).
 * - Semantics: thin forwarding wrapper. t_459ec0 receives two __fastcall register
 *   arguments (ECX and EDX). It forwards them, together with the address of the
 *   global singleton at 0x005ea388, to fn_464210: the singleton goes into ECX as
 *   the first fastcall argument, the wrapper's EDX argument stays in EDX, and the
 *   wrapper's ECX argument is pushed as the third (stack) argument. fn_464210
 *   (__fastcall, 3 args) pops that stack argument on return, so the wrapper ends
 *   with a plain ret.
 * - Inputs/outputs: arg `third` arrives in ECX, `second` in EDX; no explicit return
 *   value. Globals: the singleton object g_005ea388 (struct Fn464210Obj) is the
 *   receiver (`this`) for fn_464210.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, differing=0, lawcheck --strict-code CLEAN, PLANT OK.
 *   Emitted bytes: 51 B9 <rel32 g_005ea388> E8 <rel32 fn_464210> C3 90 90 90 90.
 */

typedef struct Fn464210Obj {
    char opaque;
} Fn464210Obj;

extern Fn464210Obj g_005ea388;

extern void fn_464210(Fn464210Obj *self, void *second, void *third);

void __fastcall t_459ec0(void *third, void *second)
{
    fn_464210(&g_005ea388, second, third);
}
