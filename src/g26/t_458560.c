/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458560..0x00458578 (24 B code / 32 B span, TU 26).
 * - Semantics: Stores three __fastcall byte arguments into consecutive globals
 *   at 0x00546BCC..0x00546BCE (cl -> g_00546bcc, dl -> g_00546bcd, stack arg -> g_00546bce).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned char g_00546bcc;
extern unsigned char g_00546bcd;
extern unsigned char g_00546bce;

void __fastcall t_458560(unsigned char a, unsigned char b, unsigned char c)
{
    g_00546bcc = a;
    g_00546bcd = b;
    g_00546bce = c;
}
