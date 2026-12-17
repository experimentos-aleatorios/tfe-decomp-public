/*
 * probes/r_497f20/READABLE.c -- Clean C reconstruction of 0x00497f20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497f20..0x00497fb4 (148 B code, 160 B span).
 * - Semantics: JPEG-like DCT coefficient statistics. Computes bit-width of
 *   abs(block[0] - ref) and increments dcHist[bits]. Then scans 63 AC
 *   coefficients in zigzag order via g_004aad9c, RLE-encoding zero runs:
 *   runs > 15 emit ZRL markers at acHist[240], then increments
 *   acHist[(zeroRun<<4)+category] for the non-zero coefficient category.
 *   A trailing zero run increments acHist[0] (EOB).
 * - Globals: g_004aad9c[63] is the zigzag/scan index table.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 160/160 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_004aad9c[63];

void __fastcall t_497f20(short *block, int ref, int *dcHist, int *acHist)
{
    int diff;
    int bits;
    int i;
    int zeroRun;
    int val;
    int *p;

    diff = block[0] - ref;
    if (diff < 0)
        diff = -diff;

    bits = 0;
    if (diff != 0) {
        do {
            bits++;
            diff >>= 1;
        } while (diff != 0);
    }

    dcHist[bits]++;

    zeroRun = 0;
    for (i = 0; i < 63; i++) {
        val = block[g_004aad9c[i]];
        if (val == 0) {
            zeroRun++;
        } else {
            if (zeroRun > 15) {
                unsigned int chunks = (unsigned int)zeroRun >> 4;
                do {
                    acHist[240]++;
                    zeroRun -= 16;
                    chunks--;
                } while (chunks != 0);
            }

            if (val < 0)
                val = -val;
            val >>= 1;

            bits = 1;
            if (val != 0) {
                do {
                    bits++;
                    val >>= 1;
                } while (val != 0);
            }

            p = &acHist[(zeroRun << 4) + bits];
            (*p)++;
            zeroRun = 0;
        }
    }

    if (zeroRun > 0)
        acHist[0]++;
}
