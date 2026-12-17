/*
 * src/g26/t_459f40.c -- Clean C reconstruction of 0x00459f40 (25 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459f40..0x00459f59 (TU 26), fastcall function.
 * - Inputs: ECX = context pointer, EDX = value.
 * - Semantics: records the value in the two tracking globals g_0054595c and
 *   g_00545968, then invokes the 0x00464550 helper with the shared object at
 *   g_005ea388, the value, and both original fastcall arguments.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_0054595c;
extern int g_00545968;
extern unsigned char g_005ea388;

extern void __fastcall fn_464550(void *obj, int value, void *context, int value2);

void __fastcall t_459f40(void *context, int value)
{
    g_0054595c = value;
    g_00545968 = value;
    fn_464550(&g_005ea388, value, context, value);
}
