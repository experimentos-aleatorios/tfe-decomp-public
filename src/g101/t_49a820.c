/*
 * probes/r_49a820/cand.c -- Clean C reconstruction of 0x0049a820 (155 B code / 160 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049a820..0x0049a8c0 (155 B code, 160 B span)
 * - Semantics: IJG libjpeg null_convert(). Copies `num_rows` scanlines of
 *   `num_components` interleaved samples (`input_buf`) into separate planar
 *   component rows (`output_buf[ci][output_row]`).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj49A820 {
    unsigned char pad0[0x18];
    unsigned int image_width;   /* +0x18 */
    unsigned char pad1c[0x18];
    int num_components;         /* +0x34 */
} Obj49A820;

void __fastcall t_49a820(Obj49A820 *cinfo, unsigned char **input_buf,
                         unsigned char ***output_buf, int output_row, int num_rows)
{
    unsigned char *inptr;
    unsigned char *outptr;
    unsigned int count;
    int num_components = cinfo->num_components;
    unsigned int num_cols = cinfo->image_width;
    int ci;

    while (--num_rows >= 0) {
        for (ci = 0; ci < num_components; ci++) {
            inptr = *input_buf;
            outptr = output_buf[ci][output_row];
            for (count = 0; count < num_cols; count++) {
                outptr[count] = inptr[ci];
                inptr += num_components;
            }
        }
        input_buf++;
        output_row++;
    }
}
