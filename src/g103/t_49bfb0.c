/*
 * src/g103/t_49bfb0.c -- Clean C reconstruction of 0x0049bfb0 (962 B code / 976 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049bfb0..0x0049c371 (962 B code / 976 B span, TU 103, GAME).
 * - Semantics: IJG libjpeg jpeg_fdct_islow (forward slow integer 8x8 DCT,
 *   row pass followed by column pass; extracted from 3-function span 0x0049bdd0..0x0049c380).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: coffobj compare_masked (0 diff) + lawcheck --strict-code + 1-byte flip plant.
 */

#define DCTSIZE 8
#define CONST_BITS 13
#define PASS1_BITS 2
#define DESCALE(x, n) (((x) + (1 << ((n) - 1))) >> (n))
#define MULTIPLY(var, const) ((short)(var) * (const))

void __fastcall t_49bfb0(int *data)
{
    int tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    int tmp10, tmp11, tmp12, tmp13;
    int z1, z2, z3, z4, z5;
    int *dataptr;
    int ctr;

    dataptr = data;
    for (ctr = DCTSIZE - 1; ctr >= 0; ctr--) {
        tmp0 = dataptr[0] + dataptr[7];
        tmp7 = dataptr[0] - dataptr[7];
        tmp1 = dataptr[1] + dataptr[6];
        tmp6 = dataptr[1] - dataptr[6];
        tmp2 = dataptr[2] + dataptr[5];
        tmp5 = dataptr[2] - dataptr[5];
        tmp3 = dataptr[3] + dataptr[4];
        tmp4 = dataptr[3] - dataptr[4];

        tmp10 = tmp0 + tmp3;
        tmp13 = tmp0 - tmp3;
        tmp11 = tmp1 + tmp2;
        tmp12 = tmp1 - tmp2;

        dataptr[0] = (tmp10 + tmp11) << PASS1_BITS;
        dataptr[4] = (tmp10 - tmp11) << PASS1_BITS;

        z1 = MULTIPLY(tmp12 + tmp13, 4433);
        dataptr[2] = DESCALE(z1 + MULTIPLY(tmp13, 6270), CONST_BITS - PASS1_BITS);
        dataptr[6] = DESCALE(z1 + MULTIPLY(tmp12, -15137), CONST_BITS - PASS1_BITS);

        z1 = tmp4 + tmp7;
        z2 = tmp5 + tmp6;
        z3 = tmp4 + tmp6;
        z4 = tmp5 + tmp7;
        z5 = MULTIPLY(z3 + z4, 9633);

        tmp4 = MULTIPLY(tmp4, 2446);
        tmp5 = MULTIPLY(tmp5, 16819);
        tmp6 = MULTIPLY(tmp6, 25172);
        tmp7 = MULTIPLY(tmp7, 12299);
        z1 = MULTIPLY(z1, -7373);
        z2 = MULTIPLY(z2, -20995);
        z3 = MULTIPLY(z3, -16069);
        z4 = MULTIPLY(z4, -3196);

        z3 += z5;
        z4 += z5;

        dataptr[7] = DESCALE(tmp4 + z1 + z3, CONST_BITS - PASS1_BITS);
        dataptr[5] = DESCALE(tmp5 + z2 + z4, CONST_BITS - PASS1_BITS);
        dataptr[3] = DESCALE(tmp6 + z2 + z3, CONST_BITS - PASS1_BITS);
        dataptr[1] = DESCALE(tmp7 + z1 + z4, CONST_BITS - PASS1_BITS);

        dataptr += DCTSIZE;
    }

    dataptr = data;
    for (ctr = DCTSIZE - 1; ctr >= 0; ctr--) {
        tmp0 = dataptr[DCTSIZE * 0] + dataptr[DCTSIZE * 7];
        tmp7 = dataptr[DCTSIZE * 0] - dataptr[DCTSIZE * 7];
        tmp1 = dataptr[DCTSIZE * 1] + dataptr[DCTSIZE * 6];
        tmp6 = dataptr[DCTSIZE * 1] - dataptr[DCTSIZE * 6];
        tmp2 = dataptr[DCTSIZE * 2] + dataptr[DCTSIZE * 5];
        tmp5 = dataptr[DCTSIZE * 2] - dataptr[DCTSIZE * 5];
        tmp3 = dataptr[DCTSIZE * 3] + dataptr[DCTSIZE * 4];
        tmp4 = dataptr[DCTSIZE * 3] - dataptr[DCTSIZE * 4];

        tmp10 = tmp0 + tmp3;
        tmp13 = tmp0 - tmp3;
        tmp11 = tmp1 + tmp2;
        tmp12 = tmp1 - tmp2;

        dataptr[DCTSIZE * 0] = DESCALE(tmp10 + tmp11, PASS1_BITS);
        dataptr[DCTSIZE * 4] = DESCALE(tmp10 - tmp11, PASS1_BITS);

        z1 = MULTIPLY(tmp12 + tmp13, 4433);
        dataptr[DCTSIZE * 2] = DESCALE(z1 + MULTIPLY(tmp13, 6270), CONST_BITS + PASS1_BITS);
        dataptr[DCTSIZE * 6] = DESCALE(z1 + MULTIPLY(tmp12, -15137), CONST_BITS + PASS1_BITS);

        z1 = tmp4 + tmp7;
        z2 = tmp5 + tmp6;
        z3 = tmp4 + tmp6;
        z4 = tmp5 + tmp7;
        z5 = MULTIPLY(z3 + z4, 9633);

        tmp4 = MULTIPLY(tmp4, 2446);
        tmp5 = MULTIPLY(tmp5, 16819);
        tmp6 = MULTIPLY(tmp6, 25172);
        tmp7 = MULTIPLY(tmp7, 12299);
        z1 = MULTIPLY(z1, -7373);
        z2 = MULTIPLY(z2, -20995);
        z3 = MULTIPLY(z3, -16069);
        z4 = MULTIPLY(z4, -3196);

        z3 += z5;
        z4 += z5;

        dataptr[DCTSIZE * 7] = DESCALE(tmp4 + z1 + z3, CONST_BITS + PASS1_BITS);
        dataptr[DCTSIZE * 5] = DESCALE(tmp5 + z2 + z4, CONST_BITS + PASS1_BITS);
        dataptr[DCTSIZE * 3] = DESCALE(tmp6 + z2 + z3, CONST_BITS + PASS1_BITS);
        dataptr[DCTSIZE * 1] = DESCALE(tmp7 + z1 + z4, CONST_BITS + PASS1_BITS);

        dataptr++;
    }
}
