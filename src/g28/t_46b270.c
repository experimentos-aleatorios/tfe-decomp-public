/*
 * src/game/t_46b270.c -- Clean C reconstruction of 0x0046b270 (16 B / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b270..0x0046b280 (GAME region, TU 28, 2 direct callers).
 * - Semantics: Thin completion wrapper -- invokes the sub-handler at 0x0046b900,
 *   then clears the tracker flag dword at 0x00a8673c back to 0 so the pending
 *   request/state latch is released once the handler has run.
 *   Sequence in code: call fn_46b900(); mov dword [0xa8673c], 0; ret.
 * - Globals: g_00a8673c (int flag, zeroed here).
 * - Callees: fn_46b900(). No IAT imports, no strings.
 * - Calling convention: __fastcall per /Gr; the callee takes no args and the
 *   flag store is a plain absolute dword write.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, relocs=2, policy check CLEAN,
 *   verify.py --plant => PLANT OK.
 */

extern int g_00a8673c;

extern void __fastcall fn_46b900(void);

void __fastcall t_46b270(void)
{
    fn_46b900();
    g_00a8673c = 0;
}
