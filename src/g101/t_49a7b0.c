/*
 * probes/r_49a7b0/cand.c -- Clean C reconstruction of 0x0049a7b0 (97 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049a7b0..0x0049a811 (TU 101, 97 B code / 112 B span).
 * - Semantics: for `count` rows, copies `this->height` bytes from each source
 *   row in `srcRows` into `(*dstRows)[col + row]`. Each source byte is read
 *   contiguously from the source row pointer, advancing by `this->stride` (+0x20)
 *   after each byte; destination row is contiguous.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj49A7B0 {
    unsigned char pad0[0x18];
    unsigned int height;       /* +0x18 */
    unsigned char pad1c[4];
    int stride;                /* +0x20 */
} Obj49A7B0;

void __fastcall t_49a7b0(Obj49A7B0 *this_, unsigned char **srcRows,
                         unsigned char ***dstRows, int col, int count)
{
    int stride = this_->stride;
    unsigned int height = this_->height;

    while (--count >= 0) {
        unsigned char *s = *srcRows++;
        unsigned char *d = (*dstRows)[col++];
        unsigned int i;

        for (i = 0; i < height; i++) {
            d[i] = *s;
            s += stride;
        }
    }
}
