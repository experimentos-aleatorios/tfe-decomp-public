/*
 * src/game/t_414ad0.c -- Clean C reconstruction of 0x00414ad0 (128 B).
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00414ad0..0x00414b4f (TU 11), __fastcall(src, dst).
 * - Semantics: When src is non-null and the destination marker is 0x7f, copy
 *   three coordinate/UV words, the trailing byte fields, and the variable
 *   point list from src to dst; then move the low flag bit from src to dst.
 * - No globals, imports, or string literals are referenced.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes.
 */

typedef struct DrawRecord {
    unsigned char header[0x0c];   /* 0x00..0x0b: unused here */
    unsigned short u0;            /* 0x0c */
    unsigned short v0;            /* 0x0e */
    unsigned short x1;            /* 0x10 */
    unsigned short y1;            /* 0x12 */
    unsigned char gap14[6];       /* 0x14..0x19 */
    unsigned short y2;            /* 0x1a */
    unsigned short u2;            /* 0x1c */
    unsigned char gap1e[14];      /* 0x1e..0x2b */
    unsigned char flags;          /* 0x2c */
    unsigned char count;          /* 0x2d */
    unsigned char aux0;           /* 0x2e */
    unsigned char aux1;           /* 0x2f */
    unsigned char marker;         /* 0x30 */
    unsigned char pad31;          /* 0x31 */
    unsigned short points[1];     /* 0x32.. */
} DrawRecord;

void __fastcall t_414ad0(DrawRecord *src, DrawRecord *dst)
{
    int i;

    if (src == 0)
        return;
    if (dst->marker != 0x7f)
        return;

    dst->y1 = src->u0;
    dst->u2 = src->v0;
    dst->y2 = src->x1;
    dst->u0 = src->u0;
    dst->x1 = src->x1;
    dst->aux0 = src->aux0;
    dst->aux1 = src->aux1;
    dst->count = src->count;

    for (i = 0; i < dst->count; i++)
        dst->points[i] = src->points[i];

    dst->flags |= 0x01;
    src->flags &= 0xfe;
}
