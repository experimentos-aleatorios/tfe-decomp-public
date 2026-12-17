/*
 * probes/r_454b80/READABLE.c -- Clean C reconstruction of 0x00454b80 (72 B / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00454b80 (TU 26, 9 direct callers).
 * - Semantics: __fastcall(p, x, y, w, h): p in ECX, x in EDX, y/w/h on stack
 *   (ret $0xC). Copies the four coordinates into two short blocks at +0x00
 *   and +0x0C, clears the trailing short/byte fields, sets +0x17 = 1.
 *   Returns p in EAX.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */
typedef struct PrimRect {
    unsigned short x0;      /* +0x00 */
    unsigned short y0;      /* +0x02 */
    unsigned short w0;      /* +0x04 */
    unsigned short h0;      /* +0x06 */
    unsigned short pad08;   /* +0x08 */
    unsigned short pad0A;   /* +0x0A */
    unsigned short x1;      /* +0x0C */
    unsigned short y1;      /* +0x0E */
    unsigned short w1;      /* +0x10 */
    unsigned short h1;      /* +0x12 */
    unsigned short field14; /* +0x14 */
    unsigned char  field16; /* +0x16 */
    unsigned char  field17; /* +0x17 */
    unsigned char  field18; /* +0x18 */
    unsigned char  field19; /* +0x19 */
    unsigned char  field1A; /* +0x1A */
    unsigned char  field1B; /* +0x1B */
} PrimRect;

PrimRect *__fastcall t_454b80(PrimRect *p, unsigned short x, unsigned short y,
                              int w, int h)
{
    p->x0 = x;
    p->y0 = y;
    p->w0 = (unsigned short)w;
    p->h0 = (unsigned short)h;
    p->x1 = x;
    p->w1 = (unsigned short)w;
    p->h1 = (unsigned short)h;
    p->field14 = 0;
    p->field16 = 0;
    p->field17 = 1;
    p->field18 = 0;
    p->field1B = 0;
    p->field1A = 0;
    p->field19 = 0;
    return p;
}
