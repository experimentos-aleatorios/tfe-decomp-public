/*
 * READABLE.c -- clean C reconstruction of PC.EXE VA 0x00470930 (14 B + 2 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: 0x00470930..0x0047093f (TU 30, GAME region).
 * - Semantics: read the 32-bit word at 0x007a09bc, pass it as the first
 *   fastcall argument to the helper at 0x0045e770, then return 0 in EAX.
 * - Globals/functions use the required auto-resolved external naming
 *   convention (`g_007a09bc`, `fn_45e770`); no raw address literals.
 * - Pure readable C: no volatile, no inline assembly, no register pins,
 *   no byte/opcode blobs, and no dummy trailing functions.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_007a09bc;
extern void __fastcall fn_45e770(int arg);

int __fastcall t_470930(void)
{
    fn_45e770(g_007a09bc);
    return 0;
}
