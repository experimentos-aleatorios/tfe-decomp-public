/*
 * probes/r_476d40/READABLE.c -- Clean C reconstruction of 0x00476d40
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00476d40..0x00476d71 (49 B code / 64 B span, TU 31).
 * - Semantics: Unlocks and frees a global handle at index, then clears both
 *   the handle and size/count slots for that index.
 * - Globals: g_007a1560[] = HGLOBAL handles, g_007a1240[] = associated slots.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef void *HGLOBAL;

__declspec(dllimport) int __stdcall GlobalUnlock(HGLOBAL hMem);
__declspec(dllimport) HGLOBAL __stdcall GlobalFree(HGLOBAL hMem);

extern HGLOBAL g_007a1560[];
extern int g_007a1240[];

void __fastcall t_476d40(int index)
{
    GlobalUnlock(g_007a1560[index]);
    GlobalFree(g_007a1560[index]);
    g_007a1240[index] = 0;
    g_007a1560[index] = 0;
}
