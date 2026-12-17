/*
 * probes/r_44daf0/READABLE.c -- Clean C reconstruction of 0x0044daf0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044daf0..0x0044db17 (39 B code / 48 B span).
 * - Semantics: Reads the flags word from *g_004b5c58; if bit 0x40000 is set,
 *   returns. Otherwise calls fn_458480(g_0044f620), fn_454bf0(g_00a4a058),
 *   then tail-calls fn_44d9a0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern unsigned int *g_004b5c58;
extern char g_0044f620[];
extern char g_00a4a058[];

extern void __fastcall fn_458480(void *p);
extern void __fastcall fn_454bf0(void *p);
extern void __fastcall fn_44d9a0(void);

void __fastcall t_44daf0(void)
{
    if (*g_004b5c58 & 0x40000)
        return;
    fn_458480(g_0044f620);
    fn_454bf0(g_00a4a058);
    fn_44d9a0();
}
