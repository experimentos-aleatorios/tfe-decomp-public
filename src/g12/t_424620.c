/*
 * probes/r_424620/READABLE.c -- Clean C reconstruction of 0x00424620 (64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00424620..0x00424660 (TU 12, GAME).
 * - Semantics: __fastcall initializer for a small record: copies three shorts from
 *   src (ecx) into dst offsets 0x14/0x16/0x18, sets code word at 0x00 to 0x24,
 *   zeroes fields at 0x04/0x38/0x3e/0x44, and broadcasts the int parameter (esp+8)
 *   into shorts at 0x2c/0x2e/0x30. Returns nothing (ret 8).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct Src {
    short x;
    short y;
    short z;
} Src;

typedef struct Dst {
    short code;          /* 0x00 */
    short field_02;      /* 0x02 */
    short field_04;      /* 0x04 */
    unsigned char _pad06[14]; /* 0x06..0x13 */
    short f14;           /* 0x14 */
    short f16;           /* 0x16 */
    short f18;           /* 0x18 */
    unsigned char _pad1a[18]; /* 0x1a..0x2b */
    short f2c;           /* 0x2c */
    short f2e;           /* 0x2e */
    short f30;           /* 0x30 */
    unsigned char _pad32[6];  /* 0x32..0x37 */
    short f38;           /* 0x38 */
    unsigned char _pad3a[4];  /* 0x3a..0x3d */
    short f3e;           /* 0x3e */
    unsigned char _pad40[4];  /* 0x40..0x43 */
    int f44;             /* 0x44 */
} Dst;

void __fastcall t_424620(const Src *src, Dst *dst, int unused, int val)
{
    dst->f14 = src->x;
    dst->f16 = src->y;
    dst->f18 = src->z;
    dst->code = 0x24;
    dst->f38 = 0;
    dst->f3e = 0;
    dst->field_04 = 0;
    dst->f30 = (short)val;
    dst->f2e = (short)val;
    dst->f2c = (short)val;
    dst->f44 = 0;
}