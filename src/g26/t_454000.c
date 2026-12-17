/* PORT NOTES:
 * 0x00454000, TU26 GAME (930 B code / 944 B span).
 * __fastcall(obj, edxParam, radius, ref, arg4c, unused, flags) -> ret 0x14.
 * Pass 1 walks the tile grid around obj and feeds each cell entry to fn_4536e0.
 * Then an object-proximity pass (only when flags & 2) that angles/clips and emits
 * through fn_453690, pass 2 clears bit 0x20 in the AnimInfo entries, and a final
 * fn_453ce0 probe halves arg4c when the two table words agree.
 */
#include <windows.h>

typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[0x20];
} AnimInfo;

typedef struct Obj {
    int x;                          /* +0x00 */
    int pad04;
    int z;                          /* +0x08 */
    unsigned char pad0C[0x1F4];
    int worldX;                     /* +0x200 */
    int pad204;
    int worldZ;                     /* +0x208 */
    unsigned char pad20C[0xB8];
    short field2C4;                 /* +0x2c4 */
} Obj;

typedef struct Ref48 {
    unsigned char pad0[0x18];
    Obj *field18;                   /* +0x18 */
} Ref48;

typedef struct Tbl5 {
    short v0;
    short v1;
    short v2;
    short v3;
    short v4;
} Tbl5;

extern int g_004c6520;
extern AnimInfo *g_00a2fa00;
extern unsigned short *g_00a35f98;
extern int g_00a6936c;
extern Tbl5 g_00a69370[];
extern Obj *g_00a2d5a0[];

extern int __fastcall fn_41ae40(int x);
extern int __fastcall fn_41ae90(int dx, int dy);
extern void __fastcall fn_453690(unsigned short a, unsigned short b, unsigned char flag);
extern void __fastcall fn_4536e0(Obj *obj, Obj *other, int radius, unsigned int idx, Tbl5 *tbl, int arg4c, int flags);
extern int __fastcall fn_453ce0(int v);

int __fastcall t_454000(Obj *obj, Obj *edxParam, int radius, Ref48 *ref, int arg4c, unsigned int unused, int flags)
{
    unsigned short *grid;
    int colMin, colMax, rowMin, rowMax;
    int col, rowOff, rowCnt;
    int ref18, rr, r;
    short ox, oz;
    int orad;
    int sx, sz, p1, p2, a1, a2, b1, b2, ang1, ang2;
    Obj *o2;

    grid = g_00a35f98 + 2;
    g_00a6936c = 0;

    colMin = -((obj->x + radius + 1) / 512);
    colMax = -((obj->x - radius - 1) / 512);
    rowMin = (obj->z - radius - 1) / 512;
    rowMax = (obj->z + radius + 1) / 512;

    for (col = colMin; col <= colMax; col++) {
        if (rowMin <= rowMax) {
            rowOff = rowMin << 9;
            rowCnt = rowMax - rowMin + 1;
            do {
                unsigned short *p = (unsigned short *)((char *)grid + grid[rowOff / 8 + col]);
                unsigned int idx = *p++;
                if (idx != 0xFFFF) {
                    do {
                        fn_4536e0(obj, edxParam, radius, idx, g_00a69370, arg4c, flags);
                        idx = *p++;
                    } while (idx != 0xFFFF);
                }
                rowOff += 0x200;
            } while (--rowCnt);
        }
    }

    rowOff = flags & 8;
    if (!rowOff)
        radius += 100;

    if (flags & 2) {
        if (ref)
            ref18 = (int)ref->field18;
        else
            ref18 = 0;
        for (col = 0; col < g_004c6520; col++) {
            o2 = g_00a2d5a0[col];
            if (o2 == (Obj *)ref || o2 == (Obj *)ref18)
                continue;
            orad = o2->field2C4;
            ox = (short)(o2->worldX >> 8);
            oz = (short)(o2->worldZ >> 8);
            sx = obj->x + ox;
            sz = obj->z - oz;
            rr = fn_41ae40(sx * sx + sz * sz);
            if (rr == 0)
                continue;
            if (rr - orad >= radius)
                continue;
            if (rowOff) {
                sx = edxParam->x + ox;
                sz = edxParam->z - oz;
            }
            p1 = (sz * orad) / rr;
            a1 = p1 - ox;
            p2 = (sx * orad) / rr;
            b1 = oz - p2;
            a2 = -(p1 + ox);
            b2 = p2 + oz;
            if (rowOff) {
                ang1 = fn_41ae90(a1 - edxParam->x, edxParam->z - b1) << 4;
                ang2 = fn_41ae90(a2 - edxParam->x, edxParam->z - b2) << 4;
            } else {
                ang1 = fn_41ae90(a1 - obj->x, obj->z - b1) << 4;
                ang2 = fn_41ae90(a2 - obj->x, obj->z - b2) << 4;
            }
            if (!rowOff)
                fn_453690((unsigned short)ang2, (unsigned short)ang1, 0x37);
            else
                fn_453690((unsigned short)ang2, (unsigned short)ang1, 0);
        }
    }

    for (col = colMin; col <= colMax; col++) {
        if (rowMin <= rowMax) {
            rowOff = rowMin << 9;
            rowCnt = rowMax - rowMin + 1;
            do {
                unsigned short *p = (unsigned short *)((char *)grid + grid[rowOff / 8 + col]);
                unsigned int idx = *p++;
                while (idx != 0xFFFF) {
                    g_00a2fa00[idx].field0 &= ~0x20u;
                    idx = *p++;
                }
                rowOff += 0x200;
            } while (--rowCnt);
        }
    }

    r = fn_453ce0(arg4c);
    if (r >= 1 && g_00a69370[0].v0 == g_00a69370[0].v1)
        r = fn_453ce0(arg4c / 2);
    return r;
}
