/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459c50..0x00459c65 (21 B code / 32 B span).
 * - Semantics: Stores sign-extended 16-bit parameter into global g_00545964
 *   and into field at offset 0xF0 of the object pointed to by g_005ea754.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 21/21 B code, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00545964;
extern int *g_005ea754;

void __fastcall t_459c50(short value)
{
    int v = (int)value;
    g_00545964 = v;
    g_005ea754[0xF0 / 4] = v;
}
