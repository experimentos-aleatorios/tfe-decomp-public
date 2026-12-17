/*
 * probes/r_498e80/READABLE.c -- Clean C reconstruction of 0x00498e80
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498e80..0x0049900a (TU 101, 394 B code / 400 B span, GAME).
 * - Semantics: forward_DCT-style integer block transform & quantization in jcdctmgr:
 *   iterates over `num_blocks` 8x8 blocks starting at (sample_data + start_row,
 *   start_col), subtracts 128 into int workspace[64], calls fdct->dct(workspace),
 *   and rounds/divides each coefficient by divisors[i] into short dst[64].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (400/400 B span, 0 differing bytes, 0 relocs),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct CompInfo {
    unsigned char pad0[0x10];
    int quant_tbl_no;               /* +0x10 */
} CompInfo;

typedef struct FdctCtrl {
    unsigned char pad0[8];
    void (__fastcall *dct)(int *block);      /* +0x8 */
    int *divisors[4];                        /* +0xc */
} FdctCtrl;

typedef struct Compress {
    unsigned char pad0[0x160];
    FdctCtrl *fdct;                 /* +0x160 */
} Compress;

void __fastcall t_498e80(Compress *cinfo, CompInfo *compptr,
                         unsigned char **sample_data, short *dst,
                         int start_row, unsigned int start_col,
                         unsigned int num_blocks)
{
    int workspace[64];
    FdctCtrl *fdct = cinfo->fdct;
    void (__fastcall *dct)(int *) = fdct->dct;
    int *divisors = fdct->divisors[compptr->quant_tbl_no];
    unsigned int bi;
    int i, elemr;

    sample_data += start_row;
    if (num_blocks > 0) {
        bi = num_blocks;
        do {
            int *workspaceptr = workspace;
            for (elemr = 0; elemr < 8; elemr++) {
                const unsigned char *elemptr = sample_data[elemr] + start_col;
                *workspaceptr++ = (int)(*elemptr++ - 128);
                *workspaceptr++ = (int)(*elemptr++ - 128);
                *workspaceptr++ = (int)(*elemptr++ - 128);
                *workspaceptr++ = (int)(*elemptr++ - 128);
                *workspaceptr++ = (int)(*elemptr++ - 128);
                *workspaceptr++ = (int)(*elemptr++ - 128);
                *workspaceptr++ = (int)(*elemptr++ - 128);
                *workspaceptr++ = (int)(*elemptr++ - 128);
            }
            dct(workspace);
            for (i = 0; i < 64; i++) {
                int qval = divisors[i];
                int temp = workspace[i];
                if (temp < 0) {
                    temp = -temp;
                    temp += qval >> 1;
                    if (temp >= qval)
                        temp /= qval;
                    else
                        temp = 0;
                    temp = -temp;
                } else {
                    temp += qval >> 1;
                    if (temp >= qval)
                        temp /= qval;
                    else
                        temp = 0;
                }
                dst[i] = (short)temp;
            }
            dst += 64;
            start_col += 8;
        } while (--bi);
    }
}
