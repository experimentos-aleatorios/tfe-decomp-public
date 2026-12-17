/*
 * probes/r_4723f0/cand.c -- Clean C reconstruction of 0x004723f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004723f0..0x00472406 (22 B code / 32 B span, TU 31).
 * - Semantics: Queries the system default language ID via GetSystemDefaultLangID(),
 *   extracts the primary language ID (low 10 bits), and stores it in g_00a866d0.
 * - Globals: g_00a866d0 (system primary language ID).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned short (__stdcall *g_004aa0b8)(void);
extern int g_00a866d0;

void __fastcall t_4723f0(void)
{
    unsigned int lang;

    lang = g_004aa0b8();
    lang = lang & 0xffff;
    g_00a866d0 = lang & 0x3ff;
}
