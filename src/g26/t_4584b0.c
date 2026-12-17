/*
 * probes/r_4584b0/READABLE.c -- Clean C reconstruction of 0x004584b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004584b0..0x00458516 (TU 26, 102 B code / 112 B span).
 * - Semantics: Deserializes a variable-format packet from `src` into `dst`.
 *   Copies flags (low 3 bits). If bit 3 is set, copies 4 shorts from
 *   src+0x0a/+0x08/+0x0c/+0x0e into dst+0x10..0x16, stores ext pointer
 *   src+0x10 at dst+0x18, and advances cursor to src+8+*(u32*)(src+8).
 *   Otherwise cursor starts at src+4. Then copies 4 trailing shorts from
 *   cursor+4/+6/+8/+10 into dst+0x04..0x0a, advances cursor by 0x0c,
 *   and stores it at dst+0x0c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B (102 B code + 16 B align), 0 differing bytes,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Dst {
    unsigned int flags;          /* +0x00 */
    short t04;                   /* +0x04 */
    short t06;                   /* +0x06 */
    short t08;                   /* +0x08 */
    short t0a;                   /* +0x0a */
    const unsigned char *cursor; /* +0x0c */
    short t10;                   /* +0x10 */
    short t12;                   /* +0x12 */
    short t14;                   /* +0x14 */
    short t16;                   /* +0x16 */
    const unsigned char *ext;    /* +0x18 */
} Dst;

void __fastcall t_4584b0(const unsigned char *src, Dst *dst)
{
    const unsigned char *p;

    dst->flags = src[0] & 7;
    if (src[0] & 8) {
        dst->t10 = *(const short *)(src + 0x0a);
        dst->t12 = *(const short *)(src + 0x08);
        dst->t14 = *(const short *)(src + 0x0c);
        dst->t16 = *(const short *)(src + 0x0e);
        dst->ext = src + 0x10;
        p = src + *(const unsigned int *)(src + 8) + 8;
    } else {
        p = src + 4;
    }

    dst->t04 = *(const short *)(p + 4);
    p += 0x0c;
    dst->t06 = *(const short *)(p - 6);
    dst->t08 = *(const short *)(p - 4);
    dst->t0a = *(const short *)(p - 2);
    dst->cursor = p;
}
