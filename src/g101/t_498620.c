/*
 * probes/r_498620/READABLE.c -- Clean C reconstruction of 0x00498620 (84 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498620..0x00498680 (TU 101, GAME).
 * - Semantics: emit_eobrun (IJG libjpeg jcphuff). If EOBRUN (+0x38) > 0,
 *   computes nbits = floor(log2(EOBRUN)), emits Huffman symbol (nbits << 4) via
 *   fn_498520, emits EOBRUN extra bits via fn_498410 if nbits != 0, flushes
 *   buffered correction bits via fn_498680, and resets EOBRUN (+0x38) and
 *   BE (+0x3c) to 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B (84 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj498620 {
    unsigned char pad0[0x34];
    int ac_huff_tbl;         /* +0x34 */
    unsigned int eobrun;     /* +0x38 */
    unsigned int be;         /* +0x3c */
    const char *bit_buffer;  /* +0x40 */
} Obj498620;

extern void __fastcall fn_498520(Obj498620 *obj, int index, int subindex);
extern void __fastcall fn_498410(Obj498620 *obj, unsigned int val, int nbits);
extern void __fastcall fn_498680(Obj498620 *obj, const char *str, unsigned int len);

void __fastcall t_498620(Obj498620 *self)
{
    int temp;
    int nbits;

    if (self->eobrun > 0) {
        temp = (int)self->eobrun;
        nbits = 0;
        while ((temp >>= 1) != 0)
            nbits++;

        fn_498520(self, self->ac_huff_tbl, nbits << 4);

        if (nbits != 0)
            fn_498410(self, self->eobrun, nbits);

        self->eobrun = 0;
        fn_498680(self, self->bit_buffer, self->be);
        self->be = 0;
    }
}
