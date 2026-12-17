/*
 * probes/r_471160/READABLE.c -- Clean C reconstruction of 0x00471160 (13 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471160..0x0047116c (TU 30, GAME region).
 * - Semantics: thin __stdcall forwarder: loads its single 4-byte stack arg
 *   and tail-passes it to fn_46f850 (0x0046f850), callee cleans 0, self cleans 4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B span (13 B code), 0 differing bytes, lawcheck CLEAN, PLANT OK.
 */

extern void __stdcall fn_46f850(int arg);

void __stdcall t_471160(int arg)
{
    fn_46f850(arg);
}
