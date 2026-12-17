/*
 * probes/r_470ec0/READABLE.c -- Clean C reconstruction of 0x00470ec0 (33 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00470ec0..0x00470ee1 (TU 30, GAME), 33 B code / 48 B span.
 * - Semantics: Range check - returns 1 if arg is within
 *   [g_007a09c8, g_007a09c8 + (g_007a09c0 << 4)], else 0.
 * - Globals: g_007a09c0 (size/count factor), g_007a09c8 (range base).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, plant OK.
 */

extern unsigned int g_007a09c0;
extern unsigned int g_007a09c8;

int __fastcall t_470ec0(unsigned int arg)
{
    unsigned int base = g_007a09c8;
    unsigned int end = base + (g_007a09c0 << 4);
    if (arg < base || arg > end)
        return 0;
    return 1;
}
