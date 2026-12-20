/*
 * src/g12/t_41d530.c -- Clean C89 reconstruction of PC.EXE 0x0041d530 (1,328 B span, TU g12)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041d530..0x0041da60 (1,328 B span, 417 insns, 7 relocs, FPO frame 0x30).
 * - Calling convention: __fastcall(ecx = index, edx = x, stack = y, z, margin, maxDist, maxSq),
 *   ret 0x14, returns short (0 = completed / no early overflow, 1 = hit while output disabled).
 * - Semantics: 2D/3D animated-shape edge collision probe (TU g12 sibling of t_41da60).
 *   Rejects (x, y) against AnimInfo[index]'s bounding box +/- margin, then walks the
 *   serialized short edge stream. For each active edge, checks per-edge AABB, face normal
 *   against g_00a5c200, perpendicular distance abs(dot) < maxDist, segment projection
 *   cross / 4096 with endpoint squared-distance caps, and (unless flags & 0x800) walks
 *   up to two variable-length sub-records to test vertical containment against z +/- 16.
 *   Records reflected/projected impulse components into g_00a5c000[g_00a5c220++] when
 *   g_00a5c204 > 0, or returns 1 immediately otherwise.
 * - Clean C89 note: Starts the first sub-record walk naturally from `off1 = 6;
 *   off1 += (int)cur[off1 + 5] * 2; off1 += 6;`, matching the exact compiler-emitted
 *   constant-folded entry (`cur[11] * 2 + 12`) and trailing `+ 6` steps with ZERO
 *   `do { ... } while (0)` barriers, ZERO `volatile`, and ZERO inline assembly.
 * - Globals: g_00a2fa00 (AnimInfo *), g_00a5c200 (ProjVec *), g_00a5c204 (int),
 *   g_00a5c220 (int), g_00a5c000 (HitOutput[]).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stdlib.h>
#pragma intrinsic(abs)

typedef struct AnimInfo {
    unsigned int  flags;        /* 0x00: flags, 0x800 = full-height edge */
    int           shapeMeta;    /* 0x04: low nibble = edge count */
    unsigned char pad08[6];     /* 0x08 */
    short         bboxLeft;     /* 0x0E: bbox min X */
    short         bboxRight;    /* 0x10: bbox max X */
    short         bboxTop;      /* 0x12: bbox min Y */
    short         bboxBottom;   /* 0x14: bbox max Y */
    short         pad16;        /* 0x16 */
    int           edgeFlags;    /* 0x18: per-edge flag nibbles */
    short        *edgeStream;   /* 0x1C: serialized short edge stream */
    int           pad20;        /* 0x20 */
} AnimInfo;

typedef struct ProjVec {
    short vx;
    short pad02;
    short vy;
    short pad06;
} ProjVec;

typedef struct HitOutput {
    int outX;
    int pad04;
    int outY;
    int pad0C;
} HitOutput;

extern int g_00a5c204;
extern int g_00a5c220;
extern HitOutput g_00a5c000[];
extern AnimInfo *g_00a2fa00;
extern ProjVec *g_00a5c200;

short __fastcall t_41d530(int index, int x, int y, int z, int margin, int maxDist, int maxSq)
{
    int flags;
    int edgeNx;
    int px;
    int by;
    int edgeNy;
    int edgeIdx;
    AnimInfo *anim;
    int fullHeight;
    int projX;
    int projY;
    int edgeCount;
    int bx;
    int ax, ay;
    int minX, maxX, minY, maxY;
    int dx, dy;
    short *cur;
    int off2, off1, subHdr;
    int dot, cross;

    anim = &g_00a2fa00[index];
    px = x;

    if (px < anim->bboxLeft - margin || px > anim->bboxRight + margin)
        return 0;
    if (y < anim->bboxTop - margin || y > anim->bboxBottom + margin)
        return 0;

    flags = anim->edgeFlags;
    cur = anim->edgeStream;
    edgeCount = anim->shapeMeta & 0xF;
    ax = -cur[0];
    ay = cur[1];
    cur += 2;

    for (edgeIdx = 0; edgeIdx < edgeCount; edgeIdx++) {
        by = cur[1];
        bx = -cur[0];
        fullHeight = anim->flags & 0x800;

        if (!fullHeight && !(flags & 7)) {
            if (flags & 8)
                cur += cur[5] + 5;
            else
                cur += 5;
            flags >>= 4;
            ax = bx;
            ay = by;
        } else {
            if (ax > bx) {
                minX = bx - margin;
                maxX = ax + margin;
            } else {
                maxX = bx + margin;
                minX = ax - margin;
            }
            if (ay > by) {
                minY = by - margin;
                maxY = ay + margin;
            } else {
                maxY = by + margin;
                minY = ay - margin;
            }

            if (px >= minX && px <= maxX && y >= minY && y <= maxY) {
                dx = px - ax;
                dy = y - ay;
                edgeNx = cur[2];
                edgeNy = cur[3];
                projX = g_00a5c200->vx;
                projY = g_00a5c200->vy;

                if (-(cur[2] * projX + cur[3] * projY) > 0) {
                    if (flags & 0xf)
                        cur += cur[5] + 5;
                    else
                        cur += 5;
                    flags >>= 4;
                    ax = bx;
                    ay = by;
                    continue;
                }

                dot = dx * edgeNx + dy * edgeNy;
                if (abs(dot) < maxDist) {
                    cross = (dx * edgeNy - dy * edgeNx) / 4096;
                    if (cross < 0) {
                        if (dx * dx + dy * dy >= maxSq) {
                            if (flags & 0xf)
                                cur += cur[5] + 5;
                            else
                                cur += 5;
                            flags >>= 4;
                            ax = bx;
                            ay = by;
                            continue;
                        }
                    } else {
                        if (cross > cur[4]) {
                            int ddx, ddy;

                            ddx = px - bx;
                            ddy = y - by;
                            if (ddx * ddx + ddy * ddy >= margin) {
                                if (flags & 0xf)
                                    cur += cur[5] + 5;
                                else
                                    cur += 5;
                                flags >>= 4;
                                ax = bx;
                                ay = by;
                                continue;
                            }
                        }
                    }

                    if (fullHeight == 0) {
                        off1 = 6;
                        fullHeight = flags & 1;
                        if (fullHeight) {
                            off1 += (int)cur[off1 + 5] * 2;
                            off1 += 6;
                            off1 += (int)cur[off1] * 3;
                            off1 += (int)cur[off1 + 1];
                            subHdr = (int)cur[off1 + 2];
                            if (subHdr != 0) {
                                if (subHdr & 0xff)
                                    off1 += (subHdr & 0xff) * 3 + 2;
                                if (subHdr & 0xff00)
                                    off1 += (subHdr >> 8) * 3 + 2;
                            }
                            subHdr = (int)cur[off1 + 3];
                            if (subHdr != 0) {
                                if (subHdr & 0xff)
                                    off1 += (subHdr & 0xff) * 4 + 1;
                                if (subHdr & 0xff00)
                                    off1 += (subHdr >> 8) * 4 + 1;
                            }
                            off1 += (int)cur[off1 + 4] * 7;
                            off1 += (int)cur[off1 + 5] * 6;
                            off1 += 6;
                        }

                        off2 = off1;
                        if (flags & 0xA) {
                            off2 += (int)cur[off2 + 5] * 2;
                            off2 += 6;
                            off2 += (int)cur[off2] * 3;
                            off2 += (int)cur[off2 + 1];
                            subHdr = (int)cur[off2 + 2];
                            if (subHdr != 0) {
                                if (subHdr & 0xff)
                                    off2 += (subHdr & 0xff) * 3 + 2;
                                if (subHdr & 0xff00)
                                    off2 += (subHdr >> 8) * 3 + 2;
                            }
                            subHdr = (int)cur[off2 + 3];
                            if (subHdr != 0) {
                                if (subHdr & 0xff)
                                    off2 += (subHdr & 0xff) * 4 + 1;
                                if (subHdr & 0xff00)
                                    off2 += (subHdr >> 8) * 4 + 1;
                            }
                            off2 += (int)cur[off2 + 4] * 7;
                            off2 += (int)cur[off2 + 5] * 6;
                            off2 += 6;
                        }

                        if (flags & 4) {
                            short hi2 = cur[off2 + 3];
                            if (z >= cur[off2 + 1] - 16 && z <= hi2 + 16)
                                goto record_hit;
                        }
                        if (flags & 2) {
                            short hi1 = cur[off1 + 3];
                            if (z >= cur[off1 + 1] - 16 && z <= hi1 + 16)
                                goto record_hit;
                        }
                        if (flags & 1) {
                            short hi0 = cur[9];
                            if (z >= cur[7] - 16 && z <= hi0 + 16)
                                goto record_hit;
                        }

                        if (flags & 0xf) {
                            cur += cur[5] + 5;
                            flags >>= 4;
                            ax = bx;
                        } else {
                            cur += 5;
                            flags >>= 4;
                            ax = bx;
                        }
                        ay = by;
                        continue;
                    }

record_hit:
                    if (g_00a5c204 > 0) {
                        g_00a5c000[g_00a5c220].outX = (edgeNy * edgeNy - edgeNx * edgeNx) * projX / 4096 / 4096;
                        g_00a5c000[g_00a5c220].outY = (edgeNx * edgeNx - edgeNy * edgeNy) * projY / 4096 / 4096;
                        g_00a5c220++;
                    } else {
                        return 1;
                    }
                }
            }

            if (flags & 0xf)
                cur += cur[5] + 5;
            else
                cur += 5;
            flags >>= 4;
            ax = bx;
            ay = by;
        }
    }

    return 0;
}
