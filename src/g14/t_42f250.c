#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/* PORT NOTES: TU 14, VA 0x0042f250..0x0042f560. Clean C reconstruction;
 * __fastcall(pos in ecx, player in edx, ctx + 3 stack args), ret 0xc. */
typedef struct {
    short x;
    short y;
    short z;
} Vec3s;

typedef struct {
    int f0;
    short f4;
    short f6;
    short f8;
    short fA;
    int fC;
    int dist10;
    int idx14;
} ScanCtx;

typedef struct {
    unsigned char pad0[0x200];
    int f200;
    int f204;
    int f208;
    unsigned char pad20c[0x3c];
    unsigned int flags248;
    unsigned int flags24c;
    unsigned int flags250;
    unsigned char pad254[0x40];
    unsigned int f294;
    unsigned char pad298[0x5a];
    unsigned char id2f2;
} Obj;

extern int g_004c651c;
extern Obj *g_004c6560;
extern Obj *g_00a2d660[];
extern int g_00a2d880, g_00a2d884, g_00a2d888;
extern int g_00a2d890, g_00a2d894, g_00a2d898;
extern short g_00a2d8a0, g_00a2d8a4, g_00a2d8a8;

extern int __fastcall fn_41ae90(int dx, int dy);
extern int __fastcall fn_441530(int arg);
extern int __fastcall fn_44bed0(int a, int b, int c, int d);

Obj *__fastcall t_42f250(Vec3s *pos, Obj *pl, ScanCtx *ctx, int a4, short a5)
{
    Obj *best;
    int bestDist;
    int idx;
    int i;

    best = 0;
    bestDist = 0x7fffffff;

    if (pl->flags248 & 1) {
        g_00a2d890 = pos->x;
        g_00a2d894 = pos->y;
        g_00a2d898 = pos->z;
        i = ctx->idx14;
        i = (i > 0) ? i : 0;
        for (; i < g_004c651c; i++) {
            Obj *cur = g_00a2d660[i];
            int dx, dy, tmp, dsq, ax, ay, az, total;
            if (cur == 0)
                continue;
            if (cur->flags248 & 0x32000000u)
                continue;
            if (cur->flags24c & 0x21000000u)
                continue;
            if (cur->flags250 & 0x3000u)
                continue;
            if (cur->id2f2 == 0x28)
                continue;
            if (ctx->idx14 == -1) {
                if (cur->f294 & 0x40000000u)
                    continue;
                if (cur->flags248 & 0x780000u)
                    continue;
            }
            dx = (pl->f200 - cur->f200) >> 8;
            dy = (pl->f208 - cur->f208) >> 8;
            dsq = dx * dx + dy * dy;
            tmp = (fn_41ae90(dx, dy) - 0x800) << 4;
            if (fn_44bed0(a4, tmp, a5, dsq) == 0)
                continue;
            ax = (cur->f200 >> 8) + pos->x;
            ay = (cur->f204 >> 4) - pos->y;
            az = (cur->f208 >> 8) - pos->z;
            total = ax * ax + ay * ay + az * az;
            if (ctx->idx14 != -1) {
                if (total > 0x15f900)
                    continue;
            }
            if (total >= bestDist)
                continue;
            g_00a2d880 = -(cur->f200 >> 8);
            g_00a2d884 = (cur->f204 >> 4) - ctx->fC;
            g_00a2d888 = cur->f208 >> 8;
            if (fn_441530(0x180))
                continue;
            if (fn_441530(ctx->f0)) {
                if (ctx->f0 == 4)
                    continue;
                ctx->f4 = g_00a2d8a0;
                ctx->f6 = g_00a2d8a4;
                ctx->f8 = g_00a2d8a8;
                best = cur;
                bestDist = total;
                idx = i + 1;
                break;
            }
            if (!(ctx->f0 & 4))
                continue;
            best = cur;
            bestDist = total;
            idx = i + 1;
            if (ctx->idx14 != -1)
                break;
        }
        ctx->dist10 = bestDist;
        ctx->idx14 = idx;
    } else if (ctx->idx14 == 0) {
        int ax, ay, d, pz;
        best = g_004c6560;
        ctx->idx14 = 1;
        ax = (g_004c6560->f200 >> 8) + pos->x;
        ay = (g_004c6560->f204 >> 4) - pos->y;
        pz = pos->z;
        d = ax * ax + ay * ay;
        ctx->dist10 = d + ((g_004c6560->f208 >> 8) - pz) * ((g_004c6560->f208 >> 8) - pz);
    }
    return best;
}
