/*
 * probes/r_485660/READABLE.c -- Clean C reconstruction of 0x00485660
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00485660..0x004856b1 (81 B code / 96 B span).
 * - Semantics: Reads `count` bits from a bitstream into `*out`. The bitstream
 *   state is `(*mask & (signed char)**bitbuf) != 0`; after each bit, `*mask <<= 1`
 *   and when it reaches 0x100 it resets to 1 and `*bitbuf` advances by one byte.
 *   `*out` is cleared to 0 on entry and shifted left by 1 per bit, with bit 0
 *   set from the current stream bit.
 * - Calling convention: __fastcall, with 2 stack args (out, count).
 *   ecx = bitbuf ptr (unsigned char **), edx = mask ptr (unsigned int *).
 * - Verification: screen.py PASS (96/96 span bytes, 0 differing),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

void __fastcall t_485660(unsigned char **bitbuf, unsigned int *mask,
                         unsigned int *out, unsigned int count)
{
    unsigned int i;

    *out = 0;
    if (count != 0) {
        for (i = count; i != 0; i--) {
            unsigned int val;

            val = *out << 1;
            *out = val;
            if (*mask & (unsigned int)*(signed char *)*bitbuf) {
                val |= 1;
                *out = val;
            }

            *mask <<= 1;
            if (*mask == 0x100) {
                *mask = 1;
                (*bitbuf)++;
            }
        }
    }
}
