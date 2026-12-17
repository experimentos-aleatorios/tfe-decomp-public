/*
 * probes/r_476350/READABLE.c -- Clean C reconstruction of 0x00476350 (18 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00476350..0x00476362 (TU 31, 18 B, 32 B span incl. padding).
 * - Semantics: Saves the edx (__fastcall second) argument to global g_00a81c40,
 *   then forwards (ecx, stack arg at 4(%esp)) to fn_476210. Callee-pops 4 bytes.
 * - Calling convention: __fastcall (ecx=a, edx=b, stack c), ret $4.
 * - Globals: g_00a81c40 (0x00a81c40), callee fn_476210 (0x00476210).
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_00a81c40;
extern void __fastcall fn_476210(int a, int c);

void __fastcall t_476350(int a, int b, int c)
{
    g_00a81c40 = b;
    fn_476210(a, c);
}
