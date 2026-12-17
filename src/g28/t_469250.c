/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469250..0x00469263 (19 B code, 32 B span with NOP padding)
 * - TU 28 / GAME, leaf function, no callers/imports/strings.
 * - Semantics: stores g_0069e280 = g_004b7d30 * g_004aa404 (all float).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (32/32 B, 0 differing), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

extern float g_004aa404;
extern float g_004b7d30;
extern float g_0069e280;

void __fastcall t_469250(void)
{
    g_0069e280 = g_004b7d30 * g_004aa404;
}
