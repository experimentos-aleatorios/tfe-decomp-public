/*
 * probes/r_46d300/READABLE.c -- Clean C reconstruction of 0x0046d300
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046d300..0x0046d330 (46 B code, 48 B span).
 * - Semantics: If global 0x007a0328 is non-null, send "stop LSMOVIE wait"
 *   and "close LSMOVIE" commands via fn_46d220, then clear the global.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_007a0328;
extern void __cdecl fn_46d220(const char *cmd);
extern const char g_004b8908[];
extern const char g_004b8918[];

void __fastcall t_46d300(void)
{
    if (g_007a0328) {
        fn_46d220(g_004b8918);
        fn_46d220(g_004b8908);
        g_007a0328 = 0;
    }
}
