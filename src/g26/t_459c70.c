/*
 * probes/r_459c70/READABLE.c -- Clean C reconstruction of 0x00459c70 (31 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459c70..0x00459c8f (TU 26, GAME).
 * - Semantics: Allocates a 0x100-byte stack buffer, passes its address to
 *   fn_46d170 (init/fill) then fn_46ce00 (consume/process), then returns.
 * - Direct callers: 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/31 B code (32 B span), 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern void __fastcall fn_46d170(void *buf);
extern void __fastcall fn_46ce00(void *buf);

void __fastcall t_459c70(void)
{
    unsigned char buf[0x100];
    fn_46d170(buf);
    fn_46ce00(buf);
}
