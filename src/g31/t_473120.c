/*
 * probes/r_473120/READABLE.c -- Clean C reconstruction of 0x00473120 (16 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00473120..0x00473130 (TU 31, GAME).
 * - Semantics: Null-checked release hook. The incoming object pointer (ecx)
 *   is tested first: when it is NULL the function returns immediately. When
 *   it is non-NULL, the global live-object counter g_00a8672c is decremented
 *   and the object destructor fn_45ee00 is tail-called with the same pointer
 *   (the tail call reuses ecx, so the destructor receives the original object).
 * - Globals: g_00a8672c (int counter, decremented on the non-NULL path).
 * - Callees: fn_45ee00(void *self) -- __fastcall object destructor, reached
 *   by tail call (jmp) rather than call/ret.
 * - Inputs/outputs: void return; no stack arguments, pointer arrives in ecx.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_00a8672c;
extern void __fastcall fn_45ee00(void *self);

void __fastcall t_473120(void *self)
{
    if (self != 0) {
        g_00a8672c--;
        fn_45ee00(self);
    }
}
