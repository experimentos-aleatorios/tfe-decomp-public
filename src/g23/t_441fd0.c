/*
 * probes/r_441fd0/cand.c -- Clean C reconstruction of 0x00441fd0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00441fd0..0x00442060 (TU 23, GAME).
 * - Semantics: Looks up a record via g_004c64a8-indexed table at 0x004b5728,
 *   reads a u16 field from a stride-28 subrecord selected by byte at +7,
 *   resolves it through fn_4066d0. If result differs from g_004c64b0, calls
 *   fn_441f60(1, result), stores result in g_004c64b0, sets bits 0xC000 in
 *   g_004c64a4, returns 1. Returns 0 if same or on any guard failure;
 *   guard failure also clears g_004c64b0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Entry16 {
    unsigned char *ptr;       /* +0 */
    unsigned char pad4[3];    /* +4 */
    unsigned char b7;         /* +7 */
    unsigned char pad8[8];    /* +8 */
} Entry16; /* sizeof == 0x10 */

extern int g_004c64b4;
extern int g_004c64a8;
extern unsigned int g_004c64a4;
extern void *g_004c64b0;
extern Entry16 g_004b5728[];

extern void * __fastcall fn_4066d0(unsigned int id);
extern void __fastcall fn_441f60(int a, void *b);

int __fastcall t_441fd0(void)
{
    unsigned int idx;
    Entry16 *e;
    unsigned int sub;
    unsigned char *base;
    void *res;

    if (g_004c64b4 != 0) {
        idx = (unsigned int)g_004c64a8;
        if (idx == 0x24 || idx == 0x25) {
            e = &g_004b5728[idx];
            sub = e->b7;
            base = e->ptr;
            res = fn_4066d0(*(unsigned short *)(base + sub * 28 + 14));
            if (res != 0) {
                if (g_004c64b0 != res) {
                    fn_441f60(1, res);
                    g_004c64b0 = res;
                    g_004c64a4 |= 0xC000;
                    return 1;
                }
                g_004c64b0 = res;
                return 0;
            }
        }
    }

    g_004c64b0 = 0;
    return 0;
}
