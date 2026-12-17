/*
 * probes/r_432c50/READABLE.c -- Clean C reconstruction of 0x00432c50 (45 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00432c50..0x00432c80 (TU 16, GAME).
 * - Semantics: Looks up 16-bit value from 16-byte-stride table g_00a362d4[p->b2f2].val,
 *   stores it to p->w2c2, and mirrors to g_00a68fcc if (p->flags248 & 1). Returns 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Table16 {
    unsigned short val;
    unsigned char pad[14];
} Table16; /* sizeof == 0x10 */

typedef struct Obj432c50 {
    unsigned char  pad_00_247[0x248];
    unsigned char  flags248;             /* +0x248 */
    unsigned char  pad_249_2c1[0x2C2 - 0x249];
    unsigned short w2c2;                 /* +0x2C2 */
    unsigned char  pad_2c4_2f1[0x2F2 - 0x2C4];
    unsigned char  b2f2;                 /* +0x2F2 */
} Obj432c50;

extern Table16 g_00a362d4[];
extern unsigned short g_00a68fcc;

int __fastcall t_432c50(Obj432c50 *p)
{
    unsigned char flags;
    unsigned int idx;
    unsigned short val;

    flags = p->flags248;
    idx = (unsigned int)p->b2f2;
    val = g_00a362d4[idx].val;
    p->w2c2 = val;

    if (flags & 1U) {
        g_00a68fcc = val;
    }
    return 0;
}
