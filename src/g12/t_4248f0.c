/*
 * probes/r_4248f0/READABLE.c -- Clean C reconstruction of 0x004248f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004248f0..0x004249b0 (192 B).
 * - Semantics: Populates a draw command struct from packed texture/color args.
 *   Table at 0x00a30b5c is indexed by byte fields of tex; entry+0x30 must be
 *   nonzero. src!=NULL copies four shorts and clears f06; src==NULL selects an
 *   alternate table index and stores it in f06.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Dst4248f0 {
    unsigned short f00; /* +0x00 */
    unsigned short pad02;
    unsigned short f04; /* +0x04 */
    unsigned short f06; /* +0x06 */
    void *f08;          /* +0x08 */
    int f0c;            /* +0x0c */
    unsigned char pad10[0x14];
    unsigned short f24; /* +0x24 */
    unsigned short f26; /* +0x26 */
    unsigned short f28; /* +0x28 */
    unsigned char pad2a[0x0e];
    unsigned short f38; /* +0x38 */
    unsigned char pad3a[2];
    unsigned short f3c; /* +0x3c */
    unsigned short f3e; /* +0x3e */
    int f40;            /* +0x40 */
} Dst4248f0;

typedef struct Src4248f0 {
    unsigned short s0;
    unsigned short s2;
    unsigned short s4;
    unsigned short s6;
} Src4248f0;

extern void *g_00a30b5c[256];

void __fastcall t_4248f0(Src4248f0 *src, Dst4248f0 *dst, int color, int tex)
{
    int idx0 = tex & 0xff;
    int t = tex >> 8;
    int idx1 = t & 0xff;
    int idx2 = (t >> 8) & 0xff;
    void *entry = g_00a30b5c[idx1];

    if (entry == 0)
        return;
    if (((int *)entry)[idx0 + 12] == 0)
        return;

    if (src != 0) {
        dst->f06 = 0;
        dst->f24 = src->s0;
        dst->f26 = src->s2;
        dst->f28 = src->s4;
        dst->f38 = src->s6;
    } else {
        void *e2 = g_00a30b5c[idx2];
        if (e2 == 0)
            return;
        idx2++;
        dst->f06 = (unsigned short)idx2;
    }

    dst->f08 = g_00a30b5c[idx1];
    dst->f0c = 0;
    {
        int s = color;
        dst->f04 = (unsigned short)idx0;
        dst->f00 = 0x2d;
        dst->f3e = (unsigned short)(s & 0xff);
        s >>= 8;
        dst->f40 = s & 0xff;
        s >>= 8;
        dst->f3c = (unsigned short)(s & 0xff);
    }
}
