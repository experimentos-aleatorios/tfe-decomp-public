/*
 * src/g11/t_417cf0.c -- Clean C reconstruction of 0x00417cf0 (1596 B code / 1600 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00417cf0..0x00418330 (TU 11 / g11, GAME).
 * - Semantics: Mesh-hierarchy shatter/debris spawner. Copies object position and
 *   rotation onto the root Node, evaluates world transforms and floor Z-limit,
 *   walks the Node child/sibling tree using a 16-entry stack, allocates free
 *   debris slots in g_00a68de0, computes per-mesh AABB center/radius, performs
 *   inlined GTE projection + depth-cue fog blending (dpcs), emits mesh debris
 *   slices via fn_4160f0/fn_416690, and triggers optional shock/effect callbacks.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 1600/1600 B (1596 B code), differing=0, 77 relocs,
 *   0 /W3 /WX warnings, lawcheck --strict-code CLEAN, PLANT OK.
 */

#include <windows.h>
#include <ctype.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <malloc.h>
#include <io.h>

typedef struct SVec {
    short x, y, z, w;
} SVec;

typedef struct Mat3x3s {
    short m00, m01, m02;
    short m10, m11, m12;
    short m20, m21, m22;
} Mat3x3s;

typedef struct Color4 {
    unsigned char r, g, b, a;
} Color4;

typedef union Color {
    int i;
    Color4 c;
} Color;

typedef struct Vec3i {
    int x, y, z;
} Vec3i;

typedef struct IfaceB {
    int pad00[4];
    void *p10;
} IfaceB;

typedef struct Iface {
    int f00;
    int pad04;
    IfaceB *b08;
    int pad0c;
    short f10;
    unsigned char t12;
    unsigned char t13;
} Iface;

typedef struct NodeChild {
    int pad00;
    unsigned char count;
    unsigned char pad05[3];
    short *verts;
    int pad0c[2];
    int f14;
    int f18;
} NodeChild;

typedef struct Node {
    int pad00;
    struct Node *next;
    int pad08;
    struct Node *child;
    short f10, f12, f14;
    char pad16[0x22];
    NodeChild *nc;
    int pad3c;
    short f40, f42, f44;
} Node;

typedef struct MainObj {
    Iface *f0;
    Node *f4;
    void *f8;
    short f0c, f0e, f10, f12;
    short f14, f16, f18;
    short f1a, f1c, f1e;
    Color color;
    unsigned int f24;
    unsigned int f28;
    unsigned char f2c;
} MainObj;

typedef struct Param4412f0 {
    int flags;
    int f04;
    short f08;
    short f0a;
    int pad0c;
} Param4412f0;

typedef struct SlotTable {
    SVec pos[16];       /* 0x00a68de0 */
    SVec rot[16];       /* 0x00a68e60 */
    int f1[16];         /* 0x00a68ee0 */
    int f2[16];         /* 0x00a68f20 */
    short used[16];     /* 0x00a68f60 */
    short thresh[16];   /* 0x00a68f80 */
    int totalCount;     /* 0x00a68fa0 */
    int pad1c4;         /* 0x00a68fa4 */
} SlotTable;

extern SVec g_00546b60;
extern Color g_00546b78;
extern unsigned char g_00546b79;
extern unsigned char g_00546b7a;
extern Mat3x3s g_00546bd8;
extern short g_00546b7c, g_00546b7e, g_00546b80;
extern int g_00546b84, g_00546b88, g_00546b8c;
extern short g_00546b94;
extern SVec g_00546b96[4];
extern short g_00546bae;
extern int g_00546bb8;
extern int g_00546bcc;
extern unsigned char g_00546bcd;
extern unsigned char g_00546bce;
extern int g_00546c38;
extern int g_00546c3c;
extern int g_00546c40;
extern Vec3i g_005d9418;
extern short g_00a37c74;
extern char g_00a5c680[];
extern int g_00a60110;
extern SlotTable g_00a68de0;
extern Color g_00a68fa8;

extern void __fastcall fn_448590(void *arg);
extern void *__fastcall fn_424b60(void *obj, int type, int a, int b);
extern void __fastcall fn_4100f0(void *obj, void *param);
extern void __fastcall fn_44e710(void *c, void *ctxArg);
extern void __fastcall fn_44e840(void *node, void *transform);
extern int __fastcall fn_4412f0(void *obj, int x, int y, Param4412f0 *p);
extern void __fastcall fn_40c600(void *o, SVec *dst);
extern int __fastcall fn_41ae40(int x);
extern int fn_418d80(void);
extern void __fastcall fn_4585e0(void *p);
extern void __fastcall fn_458630(void *p);
extern void __fastcall fn_45ef80(Vec3i *p, SVec *out, float one);
extern int __fastcall fn_4160f0(void *mesh, SVec *origin, int idx, int slot, unsigned int mode);
extern int __fastcall fn_416690(void *mesh, SVec *origin, int idx, int slot, unsigned int mode);
extern void __fastcall fn_40c780(SVec *a, int b);
extern void __fastcall fn_417c40(void *owner, SVec *holder, SVec *delta, int *angle, void *list);

void __fastcall t_417cf0(MainObj *obj, void *list, unsigned int mode)
{
    SVec v;
    Node *node;
    int count;
    int drawResult;
    int zLimit;
    int minX, minY, minZ;
    int maxX, maxY, maxZ;
    MainObj *savedObj;
    short *vp;
    SVec center;
    int vpCount;
    SVec rot;
    void *savedList;
    NodeChild *nc;
    int flags2;
    Param4412f0 param;
    Node *stack[16];
    int i;
    int flag40;

    savedList = list;
    savedObj = obj;
    drawResult = 0;
    count = 0;
    node = obj->f4;
    if (node == 0)
        return;

    flag40 = obj->f24 & 0x40;
    if (flag40)
        fn_448590(obj);

    v.x = (short)(-obj->f0c);
    node->f10 = v.x;
    v.y = obj->f0e;
    node->f12 = v.y;
    v.z = obj->f10;
    node->f14 = v.z;
    rot.x = obj->f14;
    node->f40 = rot.x;
    rot.y = obj->f16;
    node->f42 = rot.y;
    rot.z = obj->f18;
    node->f44 = rot.z;

    flags2 = mode & 2;
    if (flags2 && (obj->f24 & 0x30))
        fn_424b60(&v, 0x21, 0x808080, 0);

    if (flag40) {
        if (obj->f2c & 4) {
            if (!(obj->f2c & 8)) {
                if (obj->f0->t12 == 3 || obj->f0->t12 == 0x21)
                    fn_4100f0(obj, obj->f0->b08->p10);
            } else {
                if (obj->f0->t13 == 3 || obj->f0->t13 == 0x21)
                    fn_4100f0(obj, obj->f0->b08->p10);
            }
        }
    }

    if (obj->f8)
        fn_44e710(obj, g_00a5c680);
    else
        fn_44e840(obj->f4, g_00a5c680);

    zLimit = -obj->f0e;
    if (fn_4412f0(0, obj->f0c, obj->f10, &param)) {
        int p08 = param.f08;
        int p0a = param.f0a;
        if ((param.flags & 0x1000) && zLimit >= p0a)
            zLimit = p0a;
        else if ((param.flags & 0x4000) && zLimit >= p08)
            zLimit = p08;
    } else {
        zLimit += 100;
    }

    for (;;) {
        if (count != 0) {
            count--;
            node = stack[count];
        }
        for (;;) {
            nc = node->nc;
            if (nc != 0 && nc->verts != 0) {
                for (i = 0; i < 16; i++)
                    if (g_00a68de0.used[i] == 0)
                        break;
                if (i != 16) {
                    short *verts;
                    int n;

                    fn_40c600(node, &v);
                    g_00a68de0.thresh[i] = (short)(zLimit + v.y);
                    g_00a68de0.pos[i] = v;
                    g_00a68de0.rot[i] = rot;
                    g_00a68de0.f1[i] = 0;
                    g_00a68de0.f2[i] = 100;

                    verts = nc->verts;
                    minX = maxX = verts[0];
                    minY = maxY = verts[1];
                    minZ = maxZ = verts[2];
                    n = nc->count;
                    if (n > 1) {
                        vp = verts + 4;
                        vpCount = n - 1;
                        do {
                            if (minX > vp[0]) minX = vp[0];
                            if (minY > vp[1]) minY = vp[1];
                            if (minZ > vp[2]) minZ = vp[2];
                            if (maxX < vp[0]) maxX = vp[0];
                            if (maxY < vp[1]) maxY = vp[1];
                            if (maxZ < vp[2]) maxZ = vp[2];
                            vp += 4;
                            vpCount--;
                        } while (vpCount != 0);
                    }

                    center.x = (short)((minX + maxX) / 2);
                    center.y = (short)((minY + maxY) / 2);
                    center.z = (short)((minZ + maxZ) / 2);

                    {
                        int dist;
                        g_00a60110 = (center.x - minX) * (center.x - minX)
                                   + (center.y - minY) * (center.y - minY)
                                   + (center.z - minZ) * (center.z - minZ);
                        dist = fn_41ae40(g_00a60110);
                        dist += fn_418d80() & 0xf;
                        dist += dist >> 3;
                        g_00a60110 = dist;
                        if (dist > 0x60)
                            g_00a60110 = 0x60;
                    }

                    fn_4585e0(g_00a5c680);
                    fn_458630(g_00a5c680);

                    {
                        g_00546b60 = v;
                        g_005d9418.x = (g_00546bd8.m00 * v.x + g_00546bd8.m01 * v.y + g_00546bd8.m02 * v.z) >> 12;
                        g_005d9418.y = (g_00546bd8.m10 * v.x + g_00546bd8.m11 * v.y + g_00546bd8.m12 * v.z) >> 12;
                        g_005d9418.z = (g_00546bd8.m20 * v.x + g_00546bd8.m21 * v.y + g_00546bd8.m22 * v.z) >> 12;
                        g_005d9418.x += g_00546c38;
                        g_005d9418.y += g_00546c3c;
                        g_005d9418.z += g_00546c40;
                        g_00546bae = (short)g_005d9418.z;
                        fn_45ef80(&g_005d9418, g_00546b96, 1.0f);
                        g_00546bb8 = g_005d9418.z / 4;
                    }

                    {
                        int zz = g_00546bae;
                        if (zz > 0xbea) {
                            int dist4 = (zz - 0xbea) * 4;
                            int sv = (short)dist4;
                            int r, g, b;
                            int c = savedObj->color.i;

                            g_00546b94 = (short)dist4;
                            g_00546b78.i = c;
                            r = ((c & 0xff) * (0x1000 - sv) + (g_00546bcc & 0xff) * sv) >> 12;
                            g = (g_00546b79 * (0x1000 - sv) + g_00546bcd * sv) >> 12;
                            b = (g_00546b7a * (0x1000 - sv) + g_00546bce * sv) >> 12;
                            if (r > 255) r = 255; else if (r < 0) r = 0;
                            if (g > 255) g = 255; else if (g < 0) g = 0;
                            if (b > 255) b = 255; else if (b < 0) b = 0;

                            g_00546b78.c.r = (unsigned char)r;
                            g_00546b79 = (unsigned char)g;
                            g_00546b7c = g_00546b78.c.r;
                            g_00546b7a = (unsigned char)b;
                            g_00546b84 = g_00546b7c;
                            g_00546b7e = g_00546b79;
                            g_00546b88 = g_00546b7e;
                            g_00546b80 = g_00546b7a;
                            g_00546b8c = g_00546b80;
                            g_00a68fa8.i = g_00546b78.i;
                        } else {
                            g_00a68fa8.i = savedObj->color.i;
                        }
                    }

                    if (nc->f14)
                        drawResult = fn_4160f0(nc, &center, drawResult, i, mode);
                    if (nc->f18)
                        drawResult = fn_416690(nc, &center, drawResult, i, mode);

                    if (savedObj->f28 & 0x40000) {
                        v.w = (short)((fn_418d80() & 0x40) + g_00a60110 * 3);
                        fn_40c780(&v, g_00a37c74);
                        savedObj->f28 &= ~0x40000;
                    }

                    if (flags2)
                        fn_417c40(savedObj, &v, &center, &g_00a60110, savedList);
                }
            }

            if (node->child != 0) {
                stack[count++] = node->child;
            }
            node = node->next;
            if (node == 0)
                break;
        }
        if (count == 0)
            break;
    }
}
