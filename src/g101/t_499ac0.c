#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * probes/r_499ac0/DRAFT.c -- Clean C reconstruction of 0x00499ac0 (88 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00499ac0..0x00499b20 (TU 101).
 * - Semantics: libjpeg expand_right_edge (jcsample.c). Replicates pixval = ptr[-1]
 *   across numcols = output_cols - input_cols bytes for each of num_rows rows.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef unsigned int JDIMENSION;

void __fastcall t_499ac0(JSAMPARRAY image_data, int num_rows,
                         JDIMENSION input_cols, JDIMENSION output_cols)
{
    register JSAMPROW ptr;
    register JSAMPLE pixval;
    register int count;
    int row;
    int numcols = (int)(output_cols - input_cols);

    if (numcols > 0) {
        for (row = 0; row < num_rows; row++) {
            ptr = image_data[row] + input_cols;
            pixval = ptr[-1];
            for (count = numcols; count > 0; count--)
                *ptr++ = pixval;
        }
    }
}
