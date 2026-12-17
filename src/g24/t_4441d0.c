/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004441d0..0x004441dc (12 B, TU 24).
 * - Semantics: Clears bits in the dword pointed to by g_004b5c58
 *   (AND with 0xe7fbd9ef).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int *g_004b5c58;

void __fastcall t_4441d0(void)
{
    *g_004b5c58 &= 0xe7fbd9efu;
}
