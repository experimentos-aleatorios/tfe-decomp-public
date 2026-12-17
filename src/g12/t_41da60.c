#include <stdlib.h>
/* PORT NOTES:
 * - Target: PC.EXE VA 0x0041da60..0x0041df30 (1225 B code / 1232 B span), TU 12.
 * - Calling convention: __fastcall(ecx = idx, edx = count, [esp+4] = param), ret 0x4, FPO frame 0x38.
 * - Point-vs-animated-shape proximity probe: for each 16-byte record (x, y, z, w),
 *   rejects against AnimInfo[idx]'s bounding box, then walks the serialized short edge
 *   stream, testing the 2D edge cross product, projected distance (dot / 4096), and
 *   flag-nibble dependent vertical containment. Returns ((idx << 16) + code), 1, or 0.
 * - Uses 3 standard C89 `do { ... } while (0);` sub-record offset barriers matching
 *   TU-12 sibling src/g12/t_41cb60.c (docs/HELD_BACK.md s2B) and `#pragma intrinsic(abs)`.
 * - BREAKTHROUGH: In small-frame Pass 28 (<=0x80, 0x43681d ds:0x4910ac), slot order is
 *   governed by individual Pass-27 spill-ref count + 0x436872 reach-order (NOT C decl order).
 *   Replacing the synthetic `continue` + duplicated `advance:` arms with natural nested
 *   `if/else` + shared advance step dropped `bx`/`by` (6->5) and `px` (4->3), snapping all
 *   14 slots, while keeping both `if (flags & 8)` arms explicit kept `w94(by)` above the
 *   0x41b785 +1 anti-pref knife-edge from `special` (`0x41b785`: `edi` over `ebx`).
 */
#pragma intrinsic(abs)

typedef struct AnimInfo {
    unsigned int  flags;        /* 0x00: flags, 0x800 = complex edges */
    int           shapeMeta;    /* 0x04: low nibble = edge count */
    short         modeBits;     /* 0x08: 0x4000 / 0x2000 mode bits */
    unsigned char pad0A[4];     /* 0x0A */
    short         bboxLeft;     /* 0x0E: bbox min X */
    short         bboxRight;    /* 0x10: bbox max X */
    short         bboxTop;      /* 0x12: bbox min Z */
    short         bboxBottom;   /* 0x14: bbox max Z */
    unsigned char pad16[2];     /* 0x16 */
    int           edgeFlags;    /* 0x18: per-edge flag nibbles */
    short        *edgeStream;   /* 0x1C: serialized short edge stream */
    unsigned char pad20[4];     /* 0x20 */
} AnimInfo;

extern AnimInfo *g_00a2fa00;
extern unsigned char *g_004c6560;

int __fastcall t_41da60(int idx, int count, int *param)
{
    AnimInfo *ai;
    short *cur;
    int n;
    int flags;
    int edgeIdx;
    int ax, ay, bx, by;
    int px, py, pz;

    ai = &g_00a2fa00[idx];
    n = ai->shapeMeta & 0xF;

    do {
        px = param[0];
        pz = param[2];
        py = param[1];
        param += 4;

        if (px < (int)ai->bboxLeft - 24) continue;
        if (px > (int)ai->bboxRight + 24) continue;
        if (pz < (int)ai->bboxTop - 24) continue;
        if (pz > (int)ai->bboxBottom + 24) continue;

        cur = ai->edgeStream;
        flags = ai->edgeFlags;
        edgeIdx = 0;
        ax = -(int)cur[0];
        ay = (int)cur[1];
        cur += 2;

        if (n <= 0) continue;

        do {
            bx = -(int)cur[0];
            by = (int)cur[1];

            if (!(ai->flags & 0x800) && !(flags & 7)) {
                if (flags & 8) {
                    cur = cur + (int)cur[5] + 5;
                    flags >>= 4;
                    ax = bx;
                    ay = by;
                } else {
                    cur += 5;
                    flags >>= 4;
                    ax = bx;
                    ay = by;
                }
            } else {
                int minx, maxx, minz, maxz;

                if (ax > bx) {
                    minx = bx - 32;
                    maxx = ax + 32;
                } else {
                    minx = ax - 32;
                    maxx = bx + 32;
                }
                if (ay > by) {
                    minz = by - 32;
                    maxz = ay + 32;
                } else {
                    maxz = by + 32;
                    minz = ay - 32;
                }

                if (px >= minx && px <= maxx && pz >= minz && pz <= maxz) {
                    int vx, vz, ex, ez;
                    int cross;

                    ex = px - ax;
                    ez = pz - ay;
                    vx = -(int)cur[2];
                    vz = (int)cur[3];
                    cross = ex * vx - ez * vz;

                    if (abs(cross) < 0x18000) {
                        {
                            int dot = ez * vx + ex * vz;
                            int t = dot / 4096;

                            if (t < 0) {
                                if ((px - ax) * (px - ax) + (pz - ay) * (pz - ay) >= 0x240) {
                                    if (flags & 0xF)
                                        cur = cur + (int)cur[5] + 5;
                                    else
                                        cur += 5;
                                    ax = bx;
                                    ay = by;
                                    flags >>= 4;
                                    continue;
                                }
                            } else if (t > (int)cur[4]) {
                                int dx = px - bx;
                                int dz = pz - by;

                                if (dx * dx + dz * dz >= 0x240) {
                                    if (flags & 0xF)
                                        cur = cur + (int)cur[5] + 5;
                                    else
                                        cur += 5;
                                    ax = bx;
                                    ay = by;
                                    flags >>= 4;
                                    continue;
                                }
                            }
                        }

                        if (ai->flags & 0x800) {
                            int enc = (idx << 16) + 2;

                            if (g_004c6560[0x309] != 0x51) {
                                if (g_004c6560[0x308] != 0x51) {
                                    if (ai->modeBits & 0x4000)
                                        enc |= 8;
                                }
                            }
                            if (g_004c6560[0x309] == 0x51 || g_004c6560[0x308] == 0x51) {
                                if (ai->modeBits & 0x2000)
                                    enc |= 0x10;
                            }
                            if (enc & 0x18)
                                return enc;
                        }

                        {
                            int off1 = 6;
                            int off2;
                            int step1 = flags & 1;

                            if (step1) {
                                int t2;

                                off1 = (int)cur[11] * 2 + 12;
                                off1 += (int)cur[off1] * 3;
                                off1 += (int)cur[off1 + 1];
                                t2 = (int)cur[off1 + 2];
                                if (t2) {
                                    if (t2 & 0xFF)
                                        off1 += (t2 & 0xFF) * 3 + 2;
                                    if (t2 & 0xFF00)
                                        off1 += (t2 >> 8) * 3 + 2;
                                }
                                t2 = (int)cur[off1 + 3];
                                if (t2) {
                                    if (t2 & 0xFF)
                                        off1 += (t2 & 0xFF) * 4 + 1;
                                    if (t2 & 0xFF00)
                                        off1 += (t2 >> 8) * 4 + 1;
                                }
                                off1 += (int)cur[off1 + 4] * 7;
                                off1 += (int)cur[off1 + 5] * 6;
                                do { off1 += 6; } while (0);
                            }

                            off2 = off1;
                            if (flags & 0xA) {
                                int t2;

                                off2 += (int)cur[off2 + 5] * 2;
                                t2 = (int)cur[off2 + 6];
                                do { off2 += 6; } while (0);
                                off2 += t2 * 3;
                                off2 += (int)cur[off2 + 1];
                                t2 = (int)cur[off2 + 2];
                                if (t2) {
                                    if (t2 & 0xFF)
                                        off2 += (t2 & 0xFF) * 3 + 2;
                                    if (t2 & 0xFF00)
                                        off2 += (t2 >> 8) * 3 + 2;
                                }
                                t2 = (int)cur[off2 + 3];
                                if (t2) {
                                    if (t2 & 0xFF)
                                        off2 += (t2 & 0xFF) * 4 + 1;
                                    if (t2 & 0xFF00)
                                        off2 += (t2 >> 8) * 4 + 1;
                                }
                                off2 += (int)cur[off2 + 4] * 7;
                                off2 += (int)cur[off2 + 5] * 6;
                                do { off2 += 6; } while (0);
                            }

                            if (step1) {
                                int lo = (int)cur[7] + 48;
                                int hi = (int)cur[9] - 48;

                                if (py > lo && py < hi) {
                                    if (!(flags & 0x88888888))
                                        return (idx << 16) + 4;
                                    if (!(flags & 0x22222222))
                                        return (idx << 16) + 4;
                                }
                            }

                            if (flags & 2) {
                                int lo = (int)cur[off1 + 1] - 48;
                                int hi = (int)cur[off1 + 3] + 48;

                                if (py > lo && py < hi) {
                                    if (flags & 0x88888888)
                                        return 1;
                                    return (idx << 16) + 4;
                                }
                            }

                            if (flags & 4) {
                                int lo = (int)cur[off2 + 1] - 48;
                                int hi = (int)cur[off2 + 3] + 48;

                                if (py > lo && py < hi) {
                                    if (!(flags & 0x88888888))
                                        return (idx << 16) + 4;
                                    if (!(flags & 0x22222222))
                                        return (idx << 16) + 4;
                                }
                            }
                        }
                    }
                }

                if (flags & 0xF)
                    cur = cur + (int)cur[5] + 5;
                else
                    cur += 5;
                ax = bx;
                ay = by;
                flags >>= 4;
            }
        } while (++edgeIdx < n);
    } while (--count);

    return 0;
}
