/*
 * probes/r_45ee20/READABLE.c -- Clean C reconstruction of 0x0045ee20 (23 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ee20..0x0045ee40 (TU 27).
 * - Semantics: If global flag at 0x00546b44 is set, calls callee 0x0049d410
 *   with the `this` pointer (ecx) as argument and returns its result; otherwise
 *   returns the dword at this-0x14.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 23 B code, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

extern int g_00546b44;
extern int __cdecl fn_49d410(void *self);

int __fastcall t_45ee20(void *self)
{
    if (g_00546b44) {
        return fn_49d410(self);
    }
    return *((int *)((char *)self - 0x14));
}
