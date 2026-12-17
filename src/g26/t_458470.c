/*
 * probes/r_458470/READABLE.c -- Clean C reconstruction of 0x00458470 (3 B code + 13 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458470..0x00458480 (TU 26, GAME region).
 * - Semantics: Identity function -- returns its single __fastcall argument unchanged.
 *   14 direct callers use this as a trivial pass-through / no-op accessor.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

void *__fastcall t_458470(void *p)
{
    return p;
}
