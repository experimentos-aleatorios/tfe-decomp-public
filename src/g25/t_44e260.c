/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044e260 (12 B code / 16 B span, TU 25, GAME).
 * - Semantics: sets g_00a2d3e0[ecx] = 0x400100.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py + lawcheck --strict-code + verify.py --plant.
 */

extern unsigned int g_00a2d3e0[32];

void __fastcall t_44e260(unsigned int idx)
{
    g_00a2d3e0[idx] = 0x400100u;
}
