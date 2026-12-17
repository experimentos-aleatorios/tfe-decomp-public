/*
 * PORT NOTES:
 * Function: t_442060 (PC.EXE VA 0x00442060, TU 23, 328 B)
 * Selects mode-dependent tables from ctx+0x61, fills 16 primitive records at
 * 0x004b59c8, sets flag bit 1 beyond 6-element threshold, clears top two
 * header bits when ctx flag 0x40000 clear, copies selected word table to 0xa2d820.
 */
typedef struct Rec442060 {
    void *ptr;
    unsigned char b4;
    unsigned char b5;
    unsigned char b6;
    unsigned char b7;
    unsigned char b8;
    unsigned char b9;
    unsigned char padA[2];
    unsigned short wC;
    unsigned short wE;
} Rec442060;

typedef struct Ctx442060 {
    unsigned int flags;
    unsigned char pad4[0x5d];
    unsigned char mode;
} Ctx442060;

extern Ctx442060 *g_004b5c58;
extern Rec442060 g_004b59c8[16];
extern unsigned int g_00a2d820[16];
extern void *g_00a3683c[16];
extern unsigned int g_00a369cc[16];
extern unsigned char g_00a3694c[16];
extern void *g_00a367fc[16];
extern unsigned int g_00a3698c[16];
extern unsigned char g_00a3693c[16];
extern void *g_00a3687c[16];
extern unsigned int g_00a36a0c[16];
extern unsigned char g_00a3695c[16];
extern void *g_00a368bc[16];
extern unsigned int g_00a36a4c[16];
extern unsigned char g_00a3696c[16];
extern void *g_00a368fc[16];
extern unsigned int g_00a36a8c[16];
extern unsigned char g_00a3697c[16];

void __fastcall t_442060(void *arg)
{
    int i, k;
    void **tbl;
    unsigned char *bytes;
    void *srcA, *srcB;
    unsigned char mode;
    unsigned char *r;

    mode = g_004b5c58->mode;
    if (mode == 0) {
        tbl = g_00a3683c;
        srcA = g_00a369cc;
        bytes = g_00a3694c;
    }
    if (mode == 1) { tbl = g_00a367fc; srcA = g_00a3698c; bytes = g_00a3693c; }
    if (mode == 2) { tbl = g_00a3687c; srcA = g_00a36a0c; bytes = g_00a3695c; }
    if (mode == 3) { tbl = g_00a368bc; srcA = g_00a36a4c; bytes = g_00a3696c; }
    if (mode == 4) { tbl = g_00a368fc; srcA = g_00a36a8c; bytes = g_00a3697c; }

    for (i = 0, r = (unsigned char *)g_004b59c8 + 9;
         (int)r < (int)((unsigned char *)g_004b59c8 + 9 + 256);
         i++, r += 16, tbl++) {
        r[0] = 0x30;
        r[-1] = (unsigned char)(i + 0x2a);
        r[-5] = bytes[i];
        r[-4] = 0xff;
        r[-3] = 0x28;
        r[-2] = 0x00;
        *(void **)(r - 9) = *tbl;
        *(unsigned short *)(r + 5) = 0;
        *(unsigned short *)(r + 3) = 6;

        if (bytes[i] > 6) {
            int n;
            unsigned int *p = *tbl;
            if ((n = bytes[i] - 6) < 0) {
                /* no extra entries */
            } else {
                p = (unsigned int *)((char *)p + 4);
                for (; n >= 0; n--) {
                    *p |= 2;
                    p = (unsigned int *)((char *)p + 28);
                }
            }
        }

        if (!(g_004b5c58->flags & 0x40000)) {
            unsigned int *base = *(unsigned int **)(r - 9);
            r[-4] = 0x22;
            for (k = 0; k < bytes[i]; k++) {
                base[1] &= 0x3fffffff;
                base = (unsigned int *)((char *)base + 28);
            }
        }
    }

    {
        unsigned int *d = g_00a2d820;
        unsigned int *s = (unsigned int *)srcA;
        char *delta = (char *)s - (char *)d;
        do {
            *d = *(unsigned int *)((char *)d + (int)delta);
            d++;
        } while ((int)d < (int)(g_00a2d820 + 16));
    }
}
