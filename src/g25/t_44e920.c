#include <stddef.h>

/*
 * PORT NOTES: PC.EXE VA 0x0044e920..0x0044ef00 (1500 B code / 1504 B span), TU 25.
 * Iterative scene-graph walk: for each node of the sibling chain the current
 * transform (rotation matrix + translation) is accumulated through the
 * g_00546bd8 / g_00546c38 GTE shadow registers, the node's world position is
 * stored into node->xf, and child nodes are pushed on a local transform stack
 * that is popped when a sibling chain ends.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

typedef unsigned char u8;
typedef short i16;
typedef int i32;

typedef struct MATRIX {
    i16 m[3][3];
    i16 pad;
    i32 t[3];
} MATRIX;

typedef struct SVector {
    i16 vx, vy, vz, pad;
} SVector;

typedef struct CameraProj {
    i16 x, y, z, pad;
    i32 rx, ry, rz;
} CameraProj;

typedef struct Mat3x3s {
    i16 m00, m01, m02;
    i16 m10, m11, m12;
    i16 m20, m21, m22;
} Mat3x3s;

typedef struct Node {
    u8 pad00[0x04];
    struct Node *next;                  /* +0x04 */
    u8 pad08[0x04];
    struct Node *child;                 /* +0x0c */
    SVector vec10;                      /* +0x10 */
    MATRIX xf;                          /* +0x18 */
    u8 pad38[0x0e];
    u8 key46;                           /* +0x46 */
} Node;

typedef struct Ctx {
    u8 pad00[0x20];
    Node *root;                         /* +0x20 */
    u8 pad24[0xca];
    i16 flags[0x100];                   /* +0xee */
} Ctx;

typedef struct ScaleParam {
    i16 s0;                             /* +0x00 */
    i16 pad02;
    i16 s4;                             /* +0x04 */
    i16 flag6;                          /* +0x06 */
} ScaleParam;

typedef struct StackEnt {
    MATRIX *mat;                        /* +0x00 */
    void *mat2;                         /* +0x04 */
    Node *node;                         /* +0x08 */
} StackEnt;

extern SVector g_00546b60;
extern CameraProj g_00546b7c;
extern i16 g_00546bd8[3][3];
extern i32 g_00546c38;
extern i32 g_00546c3c;
extern i32 g_00546c40;
extern u8 g_00a2d540[];

extern void __fastcall fn_40bd90(Mat3x3s *m, i16 *v, i32 *out);
extern void __fastcall fn_40c1d0(i16 src[3][3], i16 dst[3][3]);
extern void __fastcall fn_44e690(void *obj, void *param);
extern void __fastcall fn_44ef00(void);

static __inline void __fastcall loadTranslate(const MATRIX *m)
{
    g_00546c38 = m->t[0];
    g_00546c3c = m->t[1];
    g_00546c40 = m->t[2];
}

void __fastcall t_44e920(Ctx *ctx, Node *node, MATRIX *mat, ScaleParam *scale)
{
    int i, j;
    StackEnt stk[16];
    MATRIX scaledMat;
    MATRIX localMat;
    Node *start;
    Ctx *ctxSaved;
    int sp10;
    StackEnt *ent;
    int depth;
    int mask;
    MATRIX *curMat;
    MATRIX *xf;
    MATRIX *xformMat;
    int sx, sy;

    depth = 0;
    mask = 0;
    ctxSaved = ctx;
    start = node;
    curMat = mat;

    fn_40c1d0(mat->m, g_00546bd8);
    loadTranslate(mat);
    loadTranslate(mat);

    if (scale != 0 && scale->flag6 == 1) {
        sx = scale->s0;
        sy = scale->s4;
        scaledMat.m[0][0] = (i16)((mat->m[0][0] * sx) >> 12);
        scaledMat.m[1][0] = (i16)((mat->m[1][0] * sx) >> 12);
        scaledMat.m[2][0] = (i16)((mat->m[2][0] * sx) >> 12);
        scaledMat.m[0][1] = mat->m[0][1];
        scaledMat.m[1][1] = mat->m[1][1];
        scaledMat.m[2][1] = mat->m[2][1];
        scaledMat.m[0][2] = (i16)((mat->m[0][2] * sy) >> 12);
        scaledMat.m[1][2] = (i16)((mat->m[1][2] * sy) >> 12);
        scaledMat.m[2][2] = (i16)((mat->m[2][2] * sy) >> 12);
        curMat = &scaledMat;
    }

    g_00546b60 = node->vec10;
    fn_40bd90((Mat3x3s *)g_00546bd8, &g_00546b60.vx, &g_00546b7c.rx);
    g_00546b7c.rx += g_00546c38;
    g_00546b7c.ry += g_00546c3c;
    g_00546b7c.rz += g_00546c40;
    node->xf.t[0] = g_00546b7c.rx;
    node->xf.t[1] = g_00546b7c.ry;
    node->xf.t[2] = g_00546b7c.rz;
    {
        MATRIX *xp = &node->xf;
        xp->t[0] <<= 2;
        xp->t[1] <<= 2;
        xp->t[2] <<= 2;
    }

    if (ctxSaved->root != node)
        mask = ctxSaved->flags[node->key46] & 0x1f00;

    for (;;) {
        if (depth != 0) {
            depth--;
            curMat = stk[depth].mat;
            fn_40c1d0(curMat->m, g_00546bd8);
            loadTranslate(curMat);
            loadTranslate(curMat);
            node = stk[depth].node;
        }
        do {
            ent = &stk[depth];
            if (node->child != 0) {
                ent->node = node->child;
                ent->mat = curMat;
                depth++;
                ent++;
            }
            if (node->key46 != 0)
                sp10 = ctxSaved->flags[node->key46];
            else
                sp10 = 0;
            if (mask == 0) {
                if ((sp10 & 0x1f00) == 0)
                    goto process;
            }
            if (mask == 0 || (sp10 & mask) == 0)
                goto next;
        process:
            if (node != start) {
                g_00546b60 = node->vec10;
                fn_40bd90((Mat3x3s *)g_00546bd8, &g_00546b60.vx, &g_00546b7c.rx);
                g_00546b7c.rx += g_00546c38;
                g_00546b7c.ry += g_00546c3c;
                g_00546b7c.rz += g_00546c40;
                node->xf.t[0] = g_00546b7c.rx;
                node->xf.t[1] = g_00546b7c.ry;
                node->xf.t[2] = g_00546b7c.rz;
            }
            if (node->child == 0 && node->next == 0 && (sp10 & 0x80) == 0)
                goto next;
            {
                if ((sp10 & 4) == 0) {
                    if ((sp10 & 0x20) == 0) {
                        if (sp10 & 8)
                            fn_44e690(g_00a2d540, &localMat);
                        else
                            fn_44e690(node, &localMat);
                    }
                } else {
                    for (i = 0; i < 3; i++)
                        for (j = 0; j < 3; j++)
                            localMat.m[i][j] = node->xf.m[i][j];
                    curMat = mat;
                }
                xformMat = (sp10 & 8) ? mat : curMat;

                for (i = 0; i < 3; i++)
                    for (j = 0; j < 3; j++)
                        g_00546bd8[i][j] = xformMat->m[i][j];
                loadTranslate(xformMat);

                g_00546b7c.x = localMat.m[0][0];
                g_00546b7c.y = localMat.m[1][0];
                g_00546b7c.z = localMat.m[2][0];
                fn_40bd90((Mat3x3s *)g_00546bd8, &g_00546b7c.x, &g_00546b7c.rx);
                xf = &node->xf;
                g_00546b7c.x = (i16)g_00546b7c.rx;
                g_00546b7c.y = (i16)g_00546b7c.ry;
                g_00546b7c.z = (i16)g_00546b7c.rz;
                xf->m[0][0] = g_00546b7c.x;
                xf->m[1][0] = g_00546b7c.y;
                xf->m[2][0] = g_00546b7c.z;

                g_00546b7c.x = localMat.m[0][1];
                g_00546b7c.y = localMat.m[1][1];
                g_00546b7c.z = localMat.m[2][1];
                fn_40bd90((Mat3x3s *)g_00546bd8, &g_00546b7c.x, &g_00546b7c.rx);
                g_00546b7c.x = (i16)g_00546b7c.rx;
                g_00546b7c.y = (i16)g_00546b7c.ry;
                g_00546b7c.z = (i16)g_00546b7c.rz;
                node->xf.m[0][1] = g_00546b7c.x;
                node->xf.m[1][1] = g_00546b7c.y;
                node->xf.m[2][1] = g_00546b7c.z;

                g_00546b7c.x = localMat.m[0][2];
                g_00546b7c.y = localMat.m[1][2];
                g_00546b7c.z = localMat.m[2][2];
                {
                    int vy, vx, vz;
                    vx = g_00546b7c.x;
                    vy = g_00546b7c.y;
                    vz = g_00546b7c.z;
                    g_00546b7c.rx = ((g_00546bd8[0][0] * vx + g_00546bd8[0][1] * vy) + g_00546bd8[0][2] * vz) >> 12;
                    g_00546b7c.ry = (g_00546bd8[1][0] * vx + g_00546bd8[1][1] * vy + g_00546bd8[1][2] * vz) >> 12;
                    g_00546b7c.rz = (g_00546bd8[2][0] * vx + g_00546bd8[2][1] * vy + g_00546bd8[2][2] * vz) >> 12;
                }
                fn_44ef00();
                node->xf.m[0][2] = g_00546b7c.x;
                node->xf.m[1][2] = g_00546b7c.y;
                node->xf.m[2][2] = g_00546b7c.z;

                curMat = xf;
                for (i = 0; i < 3; i++)
                    for (j = 0; j < 3; j++)
                        g_00546bd8[i][j] = curMat->m[i][j];
                loadTranslate(curMat);
                loadTranslate(curMat);
            }
        next:
            node = node->next;
        } while (node != 0);

        if (depth == 0)
            break;
    }
}
