/*
 * probes/r_4702f0/READABLE.c -- Clean C reconstruction of 0x004702F0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004702F0..0x0047033D (77 B code / 80 B span, TU 30, GAME).
 * - Semantics: Packs three byte components into a 32-bit value
 *   (0xFF0000 | a<<16 | b<<8 | c) stored in g_004b8bb4, then calls
 *   fn_47e430 (__stdcall) with the 24-bit masked color (packed & 0x00FFFFFF).
 * - Calling convention: __fastcall (ECX=a, EDX=b, stack=c).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned int g_004b8bb4;
extern void __stdcall fn_47e430(unsigned int color);

void __fastcall t_4702f0(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned int packed;

    packed = (unsigned int)a;
    packed += 0xff00;
    packed <<= 8;
    packed += (unsigned int)b;
    packed <<= 8;
    packed += (unsigned int)c;
    g_004b8bb4 = packed;
    fn_47e430(packed & 0xffffff);
}
