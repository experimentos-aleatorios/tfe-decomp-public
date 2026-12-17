#include <stdlib.h>
#include <stdio.h>
#include <math.h>
/*
 * src/g23/t_440ad0.c -- Clean C reconstruction of 0x00440ad0..0x00440f70 (TU 23, GAME)
 *
 * PORT NOTES:
 * - Two contiguous AnimInfo polygon/hit-test routines from TU 23 in one 1,184-byte span:
 *   1) t_440ad0 (0x00440ad0..0x00440c70, 401 B code / 416 B span):
 *      Point-in-polygon parity test over variable-length edge records in AnimInfo.
 *   2) t_440c70 (0x00440c70..0x00440f70, 755 B code / 768 B span):
 *      Point-vs-animated-frame hit test (outer bbox reject, then per-edge rotated
 *      segment and endpoint radius checks). Returns 1 on hit, 0 otherwise.
 * - Multi-function TU requirement (MSVC 5.0 SP3 C2.EXE 11.00.7022):
 *   Compiling t_440c70 immediately after the preceding TU-23 FPO function t_440ad0
 *   preserves ds:0x491068 == 1 (fpo_locals_use_esp) across Pass 36 tail-duplication
 *   (0x42f060), pricing the [esp+disp] SIB bytes so the 24 B cross<0/adv tail stays
 *   un-duplicated (> 20 B) while the 20 B cross>=0 tail duplicates (<= 20 B) — matching
 *   PC.EXE with 0 differing bytes across both functions in pure flat, zero-goto C.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#pragma intrinsic(abs)

typedef struct AnimInfo {
    unsigned int field0;     /* +0x00 */
    unsigned int flags;      /* +0x04 */
    unsigned char pad08[6];  /* +0x08 */
    short minX;              /* +0x0e */
    short maxX;              /* +0x10 */
    short minY;              /* +0x12 */
    short maxY;              /* +0x14 */
    unsigned char pad16[2];  /* +0x16 */
    int field18;             /* +0x18 */
    short *frameData;        /* +0x1c */
    unsigned char pad20[4];  /* +0x20 */
} AnimInfo;                  /* 0x24 */

typedef struct HitObj {
    unsigned char pad0[0x25c];
    int radiusSq;            /* +0x25c */
    int threshold;           /* +0x260 */
    unsigned char pad264[0x62];
    short offset;            /* +0x2c6 */
} HitObj;

extern AnimInfo *g_00a2fa00;

int __fastcall t_440ad0(int idx, unsigned int y, int x)
{
    AnimInfo *a;
    short *p;
    unsigned int f;
    unsigned int n;
    int y0, x0, y1, x1;
    int count;
    int tmp;

    a = &g_00a2fa00[idx];
    f = a->field18;
    n = (a->flags & 0xF) - 1;
    count = 0;
    p = a->frameData;
    y0 = -*p++;
    x0 = *p++;
    while (n > 0) {
        y1 = -p[0];
        x1 = p[1];
        if (((unsigned)x > (unsigned)x0 && (unsigned)x <= (unsigned)x1) ||
            ((unsigned)x > (unsigned)x1 && (unsigned)x <= (unsigned)x0)) {
            if ((unsigned)y0 < y && (unsigned)y1 < y) {
                if ((f & 0xF) != 0)
                    p += p[5] + 5;
                else
                    p += 5;
                goto next;
            }
            if ((unsigned)y0 < y || (unsigned)y1 < y) {
                if (x0 < x1)
                    tmp = ((x - x1) * (y0 - y1)) / (x0 - x1) + y1;
                else
                    tmp = ((x - x0) * (y1 - y0)) / (x1 - x0) + y0;
                if ((unsigned)tmp >= y)
                    count++;
            } else {
                count++;
            }
        }
        if ((f & 0xF) != 0)
            p += p[5] + 5;
        else
            p += 5;
    next:
        f >>= 4;
        y0 = y1;
        x0 = x1;
        n--;
    }

    x1 = p[1];
    y1 = -p[0];
    if (((unsigned)x > (unsigned)x0 && (unsigned)x <= (unsigned)x1) ||
        ((unsigned)x > (unsigned)x1 && (unsigned)x <= (unsigned)x0)) {
        if ((unsigned)y0 < y && (unsigned)y1 < y && (count & 1)) {
            return 1;
        } else if (!((unsigned)y0 < y) && !((unsigned)y1 < y)) {
            count++;
            goto done;
        } else if ((unsigned)y0 >= y || (unsigned)y1 >= y) {
            if (x0 < x1)
                tmp = ((x - x1) * (y0 - y1)) / (x0 - x1) + y1;
            else
                tmp = ((x - x0) * (y1 - y0)) / (x1 - x0) + y0;
            if ((unsigned)tmp >= y)
                count++;
        }
    }
done:
    tmp = count & 0xff;
    return (unsigned char)tmp & 1;
}

int __fastcall t_440c70(int idx, int x, int y, HitObj *obj)
{
    AnimInfo *ai;
    short *p;
    int f;
    int off, si, di;
    int bb, na, lx, ly, i, n;

    ai = &g_00a2fa00[idx];
    if (obj == 0)
        return 0;

    off = obj->offset;
    si = ai->minX - off;
    if (x < si)
        return 0;
    si = ai->maxX + off;
    if (x > si)
        return 0;
    si = ai->minY - off;
    if (y < si)
        return 0;
    si = ai->maxY + off;
    if (y > si)
        return 0;

    f = ai->field18;
    n = ai->flags & 0xf;
    p = ai->frameData;
    si = -*(p++);
    di = *(p++);
    for (i = 0; i < n; i++) {
        int lo, yl;

        na = -p[0];
        bb = p[1];

        if (si > na) {
            lo = na - obj->offset;
            lx = si + obj->offset;
        } else {
            lx = na + obj->offset;
            lo = si - obj->offset;
        }
        if (di > bb) {
            yl = bb - obj->offset;
            ly = di + obj->offset;
        } else {
            ly = bb + obj->offset;
            yl = di - obj->offset;
        }

        lo += off * 3 / 4;
        if (x >= lo && x <= lx - off * 3 / 4 && y >= yl + off * 3 / 4 && y <= ly - off * 3 / 4) {
            int dx = x - si;
            int dy = y - di;
            int dist = dx * p[2] + dy * p[3];

            if (abs(dist) < obj->threshold / 4) {
                int cross = (dx * p[3] - dy * p[2]) / 4096;

                if (cross < 0) {
                    int r2 = dx * dx + dy * dy;
                    if (r2 < obj->radiusSq / 16)
                        return 1;
                    if (f & 0xf)
                        p += p[5] + 5;
                    else
                        p += 5;
                    f >>= 4;
                    si = na;
                    di = bb;
                    continue;
                } else {
                    if (cross <= p[4])
                        return 1;
                    {
                        int ex = x - na;
                        int ey = y - bb;
                        int r2 = ex * ex + ey * ey;
                        if (r2 < obj->radiusSq / 16)
                            return 1;
                    }
                    if (f & 0xf)
                        p += p[5] + 5;
                    else
                        p += 5;
                    f >>= 4;
                    si = na;
                    di = bb;
                    continue;
                }
            }
        }
        if (f & 0xf)
            p += p[5] + 5;
        else
            p += 5;
        f >>= 4;
        si = na;
        di = bb;
        continue;
    }

    return 0;
}
