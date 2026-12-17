/*
 * probes/r_45ee00/READABLE.c -- Clean C reconstruction of 0x0045ee00 (19 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ee00..0x0045ee13 (TU 27, GAME).
 * - Semantics: __fastcall wrapper. Saves esi, moves ecx (this) to esi,
 *   calls fn_45eb20() returning value in eax, then calls
 *   fn_45ee40(eax_as_ecx, saved_this_as_edx), restores esi, returns.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void *__fastcall fn_45eb20(void *self);
extern void __fastcall fn_45ee40(void *obj, void *self);

void __fastcall t_45ee00(void *self)
{
    void *obj;

    obj = fn_45eb20(self);
    fn_45ee40(obj, self);
}
