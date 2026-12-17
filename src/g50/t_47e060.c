/*
 * probes/r_47e060/READABLE.c -- Clean C reconstruction of 0x0047e060 (35 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047e060..0x0047e090 (TU 50, GAME).
 * - Semantics: Reads 4 bytes in little-endian order from the buffer pointed to
 *   by ECX and returns them as a 32-bit unsigned value.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (35/48 B, 0 differing), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

unsigned int __fastcall t_47e060(const unsigned char *p)
{
    unsigned int v;
    unsigned int t;

    v = 0;
    t = 0;
    v = p[3];
    t = p[2];
    v <<= 8;
    v += t;
    t = 0;
    t = p[1];
    v <<= 8;
    v += t;
    t = 0;
    t = p[0];
    v <<= 8;
    v += t;
    return v;
}
