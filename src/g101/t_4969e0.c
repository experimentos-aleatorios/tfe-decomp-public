/*
 * probes/r_4969e0/READABLE.c -- Clean C reconstruction of 0x004969e0 (64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004969e0..0x00496a20 (TU 101, GAME).
 * - Semantics: IJG libjpeg jcopy_sample_rows(). Copies `count` sample rows of
 *   `bytes` bytes each from srcTable[srcIndex..] to dstTable[dstIndex..].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

#include <string.h>

void __fastcall t_4969e0(unsigned char **srcTable, int srcIndex, unsigned char **dstTable, int dstIndex, int count, unsigned int bytes)
{
    int row;

    srcTable += srcIndex;
    dstTable += dstIndex;
    for (row = count; row > 0; row--) {
        unsigned char *inptr = *srcTable++;
        unsigned char *outptr = *dstTable++;
        memcpy(outptr, inptr, bytes);
    }
}
