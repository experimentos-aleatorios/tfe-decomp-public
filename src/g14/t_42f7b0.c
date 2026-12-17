/*
 * probes/r_42f7b0/READABLE.c -- Clean C reconstruction of 0x0042f7b0 (33 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042f7b0..0x0042f7e0 (TU 14).
 * - Semantics: Calls fn_42f760(self, 0); then sets bit 0x2000 in the int pointed to by g_004b5c58;
 *   then calls fn_409ca0(self, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify plant OK.
 */

extern int *g_004b5c58;
extern void __fastcall fn_42f760(void *p, int x);
extern void __fastcall fn_409ca0(void *p, int x);

void __fastcall t_42f7b0(void *self)
{
    fn_42f760(self, 0);
    {
        int *p = g_004b5c58;
        int v = *p;
        v |= 0x2000;
        *p = v;
    }
    fn_409ca0(self, 0);
}
