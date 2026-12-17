/*
 * probes/r_47bc20/READABLE.c -- Clean C reconstruction of 0x0047bc20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047bc20..0x0047bca1 (129 B code / 144 B span incl. nops).
 * - Semantics: Packs 4 byte channels into a 32-bit value. Takes 3 byte inputs
 *   in ecx, edx, and stack (fastcall + 1 stack arg), plus a 4th byte on stack.
 *   For the first 3 channels it computes clamp(((v * 3) << 7) >> 8, 0, 255)
 *   and packs the result as (d<<24)|(r<<16)|(g<<8)|bb.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B span, 129 B code, 0 differing bytes, lawcheck CLEAN, PLANT OK.
 */

unsigned int __fastcall t_47bc20(unsigned char a, unsigned char b, unsigned char c, unsigned char d)
{
    int r;
    int g;
    int bb;
    unsigned int out;

    r = (a * 3) << 7;
    r >>= 8;
    if (r > 255)
        r = 255;

    g = (b * 3) << 7;
    g >>= 8;
    if (g > 255)
        g = 255;

    bb = (c * 3) << 7;
    bb >>= 8;
    if (bb > 255)
        bb = 255;

    out = (unsigned int)d << 8;
    out |= (unsigned int)r;
    out <<= 8;
    out |= (unsigned int)g;
    out <<= 8;
    out |= (unsigned int)bb;
    return out;
}
