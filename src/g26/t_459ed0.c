/*
 * probes/r_459ed0/READABLE.c -- Clean C reconstruction of 0x00459ed0 (13 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459ed0..0x00459edd (TU 26, 13 B code, 3 B nop padding).
 * - Semantics: context-binding thunk.  It forwards its two __fastcall arguments
 *   (index in ECX, destination buffer in EDX) to the string-fetch routine
 *   0x00464240 (fn_464240), supplying the engine context object at
 *   0x005ea388 as that routine's `this` pointer in ECX:
 *
 *       push edx            ; forward incoming EDX (dst)
 *       push ecx            ; forward incoming ECX (index)
 *       mov  ecx, 0x5ea388  ; this = &g_005ea388
 *       call fn_464240
 *       ret
 *
 *   fn_464240 takes (this, unused, index, dst): it validates `index` against the
 *   table count at +0x3C8 and, on success, copies the NUL-terminated row of the
 *   fixed string table (stride 0x9C at +0x0C) into `dst`, returning 1 (0 when
 *   out of range).  Its second register argument is dead, so the wrapper leaves
 *   the incoming EDX in place for it and pushes only the two live values in
 *   reverse (dst first, index second).
 * - Inputs: index (ECX), dst (EDX).  Outputs: fn_464240's success flag (EAX).
 * - Globals: g_005ea388 -- engine context owning the string table (+0x0C) and
 *   the entry count (+0x3C8).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 13/13 B code, 0 differing bytes, screen RESULT: PASS,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct GameCtx {
    char pad0[0x0C];
    char strings[1][0x9C]; /* +0x0C: fixed-size string table (stride 0x9C) */
    char pad1[0x3C8 - 0x0C - 0x9C];
    int count; /* +0x3C8: number of valid table entries */
} GameCtx;

extern GameCtx g_005ea388;

/* Fetch string table entry `index` into `dst`; returns 1 on success, 0 otherwise.
 * The second parameter is unused by the callee (register-passed, dead). */
extern int __fastcall fn_464240(GameCtx *self, int unused, int index, char *dst);

int __fastcall t_459ed0(int index, char *dst)
{
    /* `dst` doubles as the callee's dead second argument, keeping it in EDX. */
    return fn_464240(&g_005ea388, (int)dst, index, dst);
}
