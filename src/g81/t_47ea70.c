/*
 * probes/r_47ea70/READABLE.c -- Clean C reconstruction of 0x0047ea70 (32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047ea70..0x0047ea90 (TU 81, GAME).
 * - Semantics: If global HMODULE at 0x007bcefc is non-null, call
 *   KERNEL32!FreeLibrary through the IAT slot at 0x004aa0c0, then clear
 *   the handle to NULL and return 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef void *HMODULE;

extern HMODULE g_007bcefc;
extern int (__stdcall *g_004aa0c0)(HMODULE hLibModule); /* KERNEL32!FreeLibrary */

int __fastcall t_47ea70(void)
{
    HMODULE h;

    h = g_007bcefc;
    if (h != 0) {
        g_004aa0c0(h);
    }
    g_007bcefc = 0;
    return 1;
}
