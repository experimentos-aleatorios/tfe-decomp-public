#include <stdlib.h>
#include <math.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041cb60..0x0041d090 (1322 B code / 1328 B span), TU 12.
 * - Calling convention: __fastcall(Self *self, int x, int y, ...), ret 0x2c.
 * - Animation shape hit test: walks the per-cell animation table behind
 *   g_00a35f98 (base = g + 4, cell index = x / 512 + (y / 512 << 9) / 8),
 *   tests bounding boxes and shape distance/orientation records, and returns
 *   (value << 4) + kind while storing shape x through *out on a cone hit.
 * - Uses 3 standard C89 `do { ... } while (0);` offset barriers (docs/HELD_BACK.md s2B)
 *   and minimal authentic TU-12 headers (<stdlib.h> for abs, <math.h> for C2 f28).
 */
typedef struct AnimInfo {
    unsigned int   field00;   /* +0x00 */
    int            field04;   /* +0x04 */
    unsigned char  pad08[6];
    short          field0E;   /* +0x0e */
    short          field10;   /* +0x10 */
    short          field12;   /* +0x12 */
    short          field14;   /* +0x14 */
    short          pad16;     /* +0x16 */
    int            field18;   /* +0x18 */
    short         *field1C;   /* +0x1c */
    unsigned char  pad20[4];  /* +0x20 */
} AnimInfo;

typedef struct Self {
    unsigned char pad000[0x25c];
    int           field25C;   /* +0x25c */
    int           field260;   /* +0x260 */
    unsigned char pad264[0x62];
    short         field2C6;   /* +0x2c6 */
} Self;

extern AnimInfo *g_00a2fa00;
extern unsigned short *g_00a35f98;
extern short __fastcall fn_41ad00(Self *self);

int __fastcall t_41cb60(Self *self, int x, int y, int a1, int a2, int a3, int a4,
                        int px, int py, int a7, int a8, int *out, int a10)
{
    unsigned short *p = g_00a35f98 + 2;
    unsigned short cell;
    unsigned int value;
    AnimInfo *anim;
    short *rec;
    short hit;
    short inBox;
    int flags;
    int radius, prevY;
    int curX, curY;
    int count, countMax;
    int prevX;
    int has800;
    int hiX, hiY, margin;
    int off;
    int off2;
    int v;   /* shape offset */
    int idx;

    fn_41ad00(self);

    idx = x / 512 + (y / 512 << 9) / 8;
    cell = p[idx];
    p = (unsigned short *)((unsigned char *)p + cell);
    value = *p++;
    while (value != 0xffff) {
        radius = self->field2C6;
        anim = &g_00a2fa00[value];
        inBox = 1;
        if (x < anim->field0E - radius || x > anim->field10 + radius ||
            y < anim->field12 - radius || y > anim->field14 + radius)
            inBox = 0;
        if (inBox) {
            flags = anim->field18;
            countMax = anim->field04 & 0xf;
            rec = anim->field1C;
            count = 0;
            prevX = -rec[0];
            prevY = rec[1];
            rec += 2;
            if (countMax > 0) {
                has800 = anim->field00 & 0x800;
                do {
                    int loX, loY;

                    hit = 1;
                    curX = -rec[0];
                    curY = rec[1];
                    if (!has800 && !(flags & 7)) {
                        if (flags & 8)
                            rec += rec[5] + 5;
                        else
                            rec += 5;
                        flags >>= 4;
                        prevX = curX;
                        prevY = curY;
                        continue;
                    }
                    if (prevX > curX) {
                        loX = curX - radius;
                        hiX = prevX + radius;
                    } else {
                        hiX = curX + radius;
                        loX = prevX - radius;
                    }
                    if (prevY > curY) {
                        loY = curY - radius;
                        hiY = prevY + radius;
                    } else {
                        hiY = curY + radius;
                        loY = prevY - radius;
                    }
                    margin = radius * 3 / 4;
                    if (x < loX + margin || x > hiX - margin ||
                        y < loY + margin || y > hiY - margin)
                        hit = 0;
                    if (hit) {
                        int nx = rec[2];
                        int ny = rec[3];
                        int dx = x - prevX;
                        int dy = y - prevY;

                        if (abs(dx * nx + dy * ny) >= self->field260 / 4)
                            hit = 0;
                        if (hit) {
                            int cross = (dx * ny - (y - prevY) * nx) / 4096;

                            if (cross < 0) {
                                if (dx * dx + dy * dy >= self->field25C / 16)
                                    hit = 0;
                            } else if (cross > rec[4]) {
                                int ddx = x - curX;
                                int ddy = y - curY;

                                if (ddx * ddx + ddy * ddy >= self->field25C / 16)
                                    hit = 0;
                            }
                            if (hit && !has800) {
                                off = 6;
                                if (flags & 1) {
                                    off = rec[11] * 2 + 12;
                                    off += rec[off] * 3;
                                    off += rec[off + 1];
                                    v = rec[off + 2];
                                    if (v) {
                                        if (v & 0xff)
                                            off += (v & 0xff) * 3 + 2;
                                        if (v & 0xff00)
                                            off += (v >> 8) * 3 + 2;
                                    }
                                    v = rec[off + 3];
                                    if (v) {
                                        if (v & 0xff)
                                            off += (v & 0xff) * 4 + 1;
                                        if (v & 0xff00)
                                            off += (v >> 8) * 4 + 1;
                                    }
                                    off += rec[off + 4] * 7;
                                    off += rec[off + 5] * 6;
                                    do { off += 6; } while (0);
                                }
                                off2 = off;
                                if (flags & 0xa) {
                                    off2 += rec[off2 + 5] * 2;
                                    v = rec[off2 + 6];
                                    do { off2 += 6; } while (0);
                                    off2 += v * 3;
                                    off2 += rec[off2 + 1];
                                    v = rec[off2 + 2];
                                    if (v) {
                                        if (v & 0xff)
                                            off2 += (v & 0xff) * 3 + 2;
                                        if (v & 0xff00)
                                            off2 += (v >> 8) * 3 + 2;
                                    }
                                    v = rec[off2 + 3];
                                    if (v) {
                                        if (v & 0xff)
                                            off2 += (v & 0xff) * 4 + 1;
                                        if (v & 0xff00)
                                            off2 += (v >> 8) * 4 + 1;
                                    }
                                    off2 += rec[off2 + 4] * 7;
                                    off2 += rec[off2 + 5] * 6;
                                    do { off2 += 6; } while (0);
                                }
                                if (flags & 4) {
                                    short sx = -rec[off2 + 1];
                                    short sy = -rec[off2 + 3];

                                    if (px <= sx && py > sx && px > sy - 0x20) {
                                        *out = sx;
                                        return (value << 4) + 3;
                                    }
                                }
                                if (!(flags & 2) && (flags & 1)) {
                                    short sx = -rec[7];
                                    short sy = -rec[9];

                                    if (px <= sx && py > sx && px > sy - 0x20) {
                                        *out = sx;
                                        return (value << 4) + 1;
                                    }
                                }
                            }
                        }
                    }
                    if (flags & 0xf)
                        rec += rec[5] + 5;
                    else
                        rec += 5;
                    prevX = curX;
                    prevY = curY;
                    flags >>= 4;
                } while (++count < countMax);
            }
        }
        value = *p++;
    }
    return 0;
}
