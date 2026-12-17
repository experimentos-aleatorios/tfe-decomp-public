/*
 * probes/r_4575d0/READABLE.c -- Clean C reconstruction of 0x004575d0 (25 B, TU 26)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004575d0..0x004575e9 (32 B span, 25 B code + 7 B nop padding).
 * - Semantics: __fastcall wrapper. It takes (ecx=a, edx=b, stack c), reloads ecx
 *   with &g_004c6918, and calls fn_454a60(obj, edx, a, b, c). The return value is
 *   stored in g_004c6568 and returned.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, plant OK.
 */

extern void *g_004c6918;
extern int g_004c6568;
extern int __fastcall fn_454a60(void *obj, int edx_arg, int a, int b, int c);

int __fastcall t_4575d0(int a, int b, int c)
{
    g_004c6568 = fn_454a60(&g_004c6918, b, a, b, c);
    return g_004c6568;
}
