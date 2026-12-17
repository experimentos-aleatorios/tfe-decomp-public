/*
 * probes/r_466890/cand.c -- clean C reconstruction of PC.EXE 0x00466890
 * (386 B code / 400 B span, TU 28, GAME).
 *
 * PORT NOTES:
 * - Walks the record table g_00671618 (stride 0x14) for g_0069e25c entries.
 *   Whenever the (id, flags) pair changes it re-programs the draw device
 *   g_005e9cd0 through vtable slot 23 (0x5c): id 0x13/0x14 = blend mode,
 *   id 0x15 = dither/texture mode, id 0x29 = depth test, id 1 = prim mask.
 *   The record is then queued through slot 29 (0x74) with
 *   (6, 3, &block[blk], arg, 4) and g_00510570 is bumped.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c), wibo 1.2.0.
 */

typedef struct Rec {
    int id;      /* +0x00  compared with the previous record's id     */
    int flags;   /* +0x04  compared with the previous record's flags  */
    int pad;     /* +0x08  not used by this routine                   */
    int arg;     /* +0x0c  5th argument of the slot-29 call           */
    int blk;     /* +0x10  index into the 32-byte block table         */
} Rec;           /* sizeof == 0x14 */

typedef struct Blk32 {
    unsigned char b[32];
} Blk32;

typedef struct Dev {
    void **vt;
} Dev;

extern Rec g_00671618[];
extern Blk32 g_005f1618[];
extern Dev *g_005e9cd0;
extern int g_0069e25c;   /* number of records to process */
extern int g_00510570;   /* records queued so far        */
extern int g_005e8edc;
extern int g_005e9d90;
extern int g_005e9dc0;
extern int g_005e9dc4;
extern int g_005e9dc8;

typedef void (__stdcall *DevSetFn)(Dev *dev, int id, int value);
typedef void (__stdcall *DevDrawFn)(Dev *dev, int a, int b, Blk32 *blk,
                                    int arg, int c);

#define DEV_SET(id, value) \
    ((DevSetFn)(void *)g_005e9cd0->vt[23])(g_005e9cd0, (id), (value))
#define DEV_DRAW(a, b, blk, arg, c) \
    ((DevDrawFn)(void *)g_005e9cd0->vt[29])(g_005e9cd0, (a), (b), (blk), \
                                            (arg), (c))

void __fastcall t_466890(void)
{
    int prevFlags = 0;
    int prevId = 0;
    int i;

    for (i = 0; i < g_0069e25c; i++) {
        const Rec *r = &g_00671618[i];
        int arg = r->arg;
        int id = r->id;
        int flags = r->flags;
        int blk = r->blk;

        if (prevId != id || prevFlags != flags) {
            int cur = id;

            if ((flags & 0x3e) == 0) {
                DEV_SET(0x15, 2);
                DEV_SET(0x13, g_005e9dc0);
                DEV_SET(0x14, g_005e9dc4);
            } else {
                if ((flags & 0x14) != 0 && g_005e9dc8 != 0) {
                    DEV_SET(0x13, 2);
                    DEV_SET(0x14, 2);
                } else {
                    DEV_SET(0x13, g_005e9dc0);
                    DEV_SET(0x14, g_005e9dc4);
                }
                if (g_005e8edc == 1)
                    DEV_SET(0x29, 1);
                DEV_SET(0x15, g_005e9d90);
            }

            if (cur == -1)
                cur = 0;
            DEV_SET(1, cur);
            prevId = id;
            prevFlags = flags;
        }

        DEV_DRAW(6, 3, &g_005f1618[blk], arg, 4);
        g_00510570++;
    }
}
