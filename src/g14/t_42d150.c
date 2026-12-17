/*
 * probes/r_42d150/cand.c -- Clean C reconstruction of 0x0042d150 (13 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042d150..0x0042d15d (13 B code + 3 B align = 16 B span).
 * - Semantics: adds (g_00a37d68 - 1) to *p; global is read but not written back.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Calling convention: __fastcall (ecx = pointer arg).
 */

extern int g_00a37d68;

void __fastcall t_42d150(int *p)
{
    *p += g_00a37d68 - 1;
}
