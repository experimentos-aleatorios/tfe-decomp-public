/*
 * READABLE.c -- Clean C reconstruction of PC.EXE @ 0x00406650 (53 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00406650..0x0040668f (GAME, TU 0).
 * - Semantics: returns a status/control nibble derived from three adjacent globals.
 *   If the enable byte at 0x004c6360 is 0xFF, the function returns 0. Otherwise it
 *   reads the 16-bit value at 0x004c6362, bitwise-inverts it, and checks the
 *   masked mode byte at 0x004c6361. For mode 0x40 it returns 1 when bit 0x4000
 *   of the inverted value is set, 2 when bit 0x08 is set, and 0 otherwise.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern unsigned char g_004c6360;
extern unsigned char g_004c6361;
extern unsigned short g_004c6362;

unsigned char __fastcall t_406650(void)
{
    unsigned int x;
    unsigned char c;

    if (g_004c6360 != 0xFF) {
        x = g_004c6362;
        c = g_004c6361;
        x = ~x;
        c &= 0xF0;
        x &= 0xFFFF;

        if (c == 0x40) {
            if (x & 0x4000)
                return 1;
            if (x & 0x08)
                return 2;
        }
    }
    return 0;
}
