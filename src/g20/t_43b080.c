/*
 * probes/r_43b080/READABLE.c -- Clean C reconstruction of 0x0043b080 (35 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0043b080..0x0043b0a3 (TU 20, GAME region).
 * - Semantics: Initializes two 16-bit globals at 0x00a371da/0x00a371dc to 1
 *   and three 32-bit globals at 0x004c6498/0x004c649c/0x004c64a0 to 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */

extern short g_00a371da;
extern short g_00a371dc;
extern int g_004c6498;
extern int g_004c649c;
extern int g_004c64a0;

void __fastcall t_43b080(void)
{
    g_00a371dc = 1;
    g_00a371da = 1;
    g_004c6498 = 0;
    g_004c649c = 0;
    g_004c64a0 = 0;
}
