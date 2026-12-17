#include <windows.h>
#include <string.h>

#pragma intrinsic(memcpy)

/*
 * PORT NOTES: PC.EXE VA 0x0044ef30 (TU 25, 1680 B span).
 * Iterative scene-graph walk: each node of the sibling chain is projected
 * through the g_00546bd8 transform shadow, cached in a 22-entry MATRIX table
 * indexed by node->key46, and children are pushed on a 6-deep transform stack.
 * The camera basis/translation globals are mirrored from g_00a5c680 at entry.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

typedef unsigned char u8;
typedef short i16;
typedef int i32;

typedef struct Mat3x3s {
    i16 m[3][3];
} Mat3x3s;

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

typedef struct Node {
    u8 pad00[0x04];
    struct Node *next;                  /* +0x04 */
    u8 pad08[0x04];
    struct Node *child;                 /* +0x0c */
    SVector vec10;                      /* +0x10 */
    MATRIX xf;                          /* +0x18 */
    u8 pad38[0x0c];
    i16 f44;                            /* +0x44 */
    u8 key46;                           /* +0x46 */
    u8 pad47;
    i16 f48;                            /* +0x48 */
    i16 pad4a;
    i16 f4c;                            /* +0x4c */
} Node;

typedef struct ScaleParam {
    i16 s0;                             /* +0x00 */
    i16 pad02;
    i16 s4;                             /* +0x04 */
    i16 flag6;                          /* +0x06 */
} ScaleParam;

typedef struct Ctx {
    u8 pad00[0x0c];
    i32 f0c;                            /* +0x0c */
    i32 f10;                            /* +0x10 */
    u8 pad14[0x0c];
    Node *root;                         /* +0x20 */
    u8 pad24[0xca];
    i16 flags[22];                      /* +0xee: indexed by key46 (<= 0x15) */
    u8 pad11a[0x116];
    ScaleParam sp;                      /* +0x230 */
    u8 pad238[0x14];
    i32 f24c;                           /* +0x24c */
    u8 pad250[0x82];
    i16 w2d2;                           /* +0x2d2 */
    i16 w2d4;                           /* +0x2d4 */
    u8 pad2d6[0x2f];
    u8 key305;                          /* +0x305 */
} Ctx;

typedef struct StackEnt {
    MATRIX *mat;                        /* +0x00 */
    MATRIX *mat2;                       /* +0x04 */
    Node *node;                         /* +0x08 */
} StackEnt;

extern MATRIX g_00a5c680;
extern MATRIX g_00a2d3a0;
extern MATRIX g_00a2d3c0;
extern Mat3x3s g_00546bd8;
extern i32 g_00546c38;
extern i32 g_00546c3c;
extern i32 g_00546c40;
extern SVector g_00546b60;
extern CameraProj g_00546b7c;
extern i16 g_004ae9c0[];
extern i32 g_004c6534;

extern void __fastcall fn_40bd90(Mat3x3s *m, i16 *v, i32 *out);
extern void __fastcall fn_44e690(Node *obj, void *param);
extern void __fastcall fn_44e6c0(Node *obj, void *param);
extern void __fastcall fn_44ef00(void);
extern i32 __fastcall fn_44f870(i32 a, i32 b, i32 shift);

static __inline void __fastcall loadTranslate(const MATRIX *m)
{
    g_00546c38 = m->t[0];
    g_00546c3c = m->t[1];
    g_00546c40 = m->t[2];
}

void __fastcall t_44ef30(Ctx *ctx)
{
    int i, j;
    int depth;
    StackEnt *ent;
    Ctx *ctxSaved;
    int mask;
    Node *start;
    StackEnt stk[6];
    MATRIX buf[22];
    MATRIX *curMat;
    MATRIX *mat2;
    Node *node;
    ScaleParam *sp;
    i16 saved, t;

    node = ctx->root;
    ctxSaved = ctx;
    depth = 0;
    sp = &ctx->sp;
    start = node;
    curMat = &g_00a5c680;
    mat2 = curMat;
    g_00546bd8 = *(Mat3x3s *)&g_00a5c680;
    g_00546c38 = g_00a5c680.t[0];
    g_00546c3c = g_00a5c680.t[1];
    g_00546c40 = g_00a5c680.t[2];
    if (sp != 0 && sp->flag6 == 1) {
        g_00a2d3c0.m[0][0] = (g_00a5c680.m[0][0] * sp->s0) >> 12;
        g_00a2d3c0.m[1][0] = (g_00a5c680.m[1][0] * sp->s0) >> 12;
        g_00a2d3c0.m[2][0] = (g_00a5c680.m[2][0] * sp->s0) >> 12;
        g_00a2d3c0.m[0][1] = g_00a5c680.m[0][1];
        g_00a2d3c0.m[1][1] = g_00a5c680.m[1][1];
        g_00a2d3c0.m[2][1] = g_00a5c680.m[2][1];
        g_00a2d3c0.m[0][2] = (g_00a5c680.m[0][2] * sp->s4) >> 12;
        g_00a2d3c0.m[1][2] = (g_00a5c680.m[1][2] * sp->s4) >> 12;
        g_00a2d3c0.m[2][2] = (g_00a5c680.m[2][2] * sp->s4) >> 12;
        curMat = (MATRIX *)&g_00a2d3c0;
        mat2 = curMat;
    }

    do {
        if (depth != 0) {
            depth--;
            mat2 = stk[depth].mat2;
            curMat = stk[depth].mat;
            node = stk[depth].node;
            for (i = 0; i < 3; i++)
                for (j = 0; j < 3; j++)
                    g_00546bd8.m[i][j] = mat2->m[i][j];
            loadTranslate(mat2);
            loadTranslate(curMat);
        }
        ent = &stk[depth];
        do {
            if (node->child != 0) {
                ent->node = node->child;
                ent->mat = curMat;
                ent->mat2 = mat2;
                depth++;
                ent++;
            }
            if (node->key46 != 0)
                mask = ctxSaved->flags[node->key46];
            else
                mask = 0;
            if (node->key46 <= 0x15) {
                g_00546b60 = node->vec10;
                fn_40bd90(&g_00546bd8, &g_00546b60.vx, &g_00546b7c.rx);
                g_00546b7c.rx += g_00546c38;
                g_00546b7c.ry += g_00546c3c;
                g_00546b7c.rz += g_00546c40;
                {
                    int *tp = &buf[node->key46].t[0];
                    tp[0] = g_00546b7c.rx;
                    tp[1] = g_00546b7c.ry;
                    tp[2] = g_00546b7c.rz;
                }
                if (node->child != 0 || node->next != 0 || (mask & 0x80) != 0) {
                    if (node == start || (node == start->next && ctxSaved->key305 == 9)) {
                        saved = node->f44;
                        if (node == start && (ctxSaved->f10 != 0 || ctxSaved->f0c != 0))
                            node->f44 = fn_44f870(ctxSaved->w2d2 >> 4, saved >> 4, 1) << 4;
                        fn_44e690(node, &g_00a2d3a0);
                        node->f44 = saved;
                    } else {
                        if (node == start->next) {
                            if (ctxSaved->f24c & 0x80400000) {
                                node->f48 = (g_004ae9c0[g_004c6534] << 11) >> 14;
                                g_004c6534 = (g_004c6534 + 0x80) & 0xfff;
                            } else {
                                t = node->f48;
                                node->f48 = t - (t >> 2);
                            }
                            t = node->f4c;
                            node->f4c = t + ((ctxSaved->w2d4 - t) >> 2);
                        }
                        fn_44e6c0(node, &g_00a2d3a0);
                    }
                    for (i = 0; i < 3; i++)
                        for (j = 0; j < 3; j++)
                            g_00546bd8.m[i][j] = mat2->m[i][j];
                    loadTranslate(mat2);

                    g_00546b7c.x = g_00a2d3a0.m[0][0];
                    g_00546b7c.y = g_00a2d3a0.m[1][0];
                    g_00546b7c.z = g_00a2d3a0.m[2][0];
                    fn_40bd90(&g_00546bd8, &g_00546b7c.x, &g_00546b7c.rx);
                    g_00546b7c.y = (i16)g_00546b7c.ry;
                    g_00546b7c.x = (i16)g_00546b7c.rx;
                    g_00546b7c.z = (i16)g_00546b7c.rz;
                    {
                        MATRIX *bp = &buf[node->key46];
                        bp->m[0][0] = g_00546b7c.x;
                        bp->m[1][0] = g_00546b7c.y;
                        bp->m[2][0] = g_00546b7c.z;
                    }

                    g_00546b7c.x = g_00a2d3a0.m[0][1];
                    g_00546b7c.y = g_00a2d3a0.m[1][1];
                    g_00546b7c.z = g_00a2d3a0.m[2][1];
                    fn_40bd90(&g_00546bd8, &g_00546b7c.x, &g_00546b7c.rx);
                    g_00546b7c.y = (i16)g_00546b7c.ry;
                    g_00546b7c.x = (i16)g_00546b7c.rx;
                    g_00546b7c.z = (i16)g_00546b7c.rz;
                    {
                        short *mp = &buf[node->key46].m[0][1];
                        mp[0] = g_00546b7c.x;
                        mp[3] = g_00546b7c.y;
                        mp[6] = g_00546b7c.z;
                    }

                    g_00546b7c.x = g_00a2d3a0.m[0][2];
                    g_00546b7c.y = g_00a2d3a0.m[1][2];
                    g_00546b7c.z = g_00a2d3a0.m[2][2];
                    g_00546b7c.rx = (g_00546bd8.m[0][0] * g_00a2d3a0.m[0][2] + g_00546bd8.m[0][1] * g_00a2d3a0.m[1][2] + g_00546bd8.m[0][2] * g_00a2d3a0.m[2][2]) >> 12;
                    g_00546b7c.ry = (g_00546bd8.m[1][0] * g_00a2d3a0.m[0][2] + g_00546bd8.m[1][1] * g_00a2d3a0.m[1][2] + g_00546bd8.m[1][2] * g_00a2d3a0.m[2][2]) >> 12;
                    g_00546b7c.rz = (g_00546bd8.m[2][0] * g_00a2d3a0.m[0][2] + g_00546bd8.m[2][1] * g_00a2d3a0.m[1][2] + g_00546bd8.m[2][2] * g_00a2d3a0.m[2][2]) >> 12;
                    fn_44ef00();
                    {
                        short *mp = &buf[node->key46].m[0][2];
                        mp[0] = g_00546b7c.x;
                        mp[3] = g_00546b7c.y;
                        mp[6] = g_00546b7c.z;
                    }

                    if (node == start->next->next || (mask & 0x20) != 0)
                        node->xf = buf[node->key46];
                    curMat = &node->xf;
                    mat2 = &buf[node->key46];
                    for (i = 0; i < 3; i++)
                        for (j = 0; j < 3; j++)
                            g_00546bd8.m[i][j] = mat2->m[i][j];
                    loadTranslate(mat2);
                    loadTranslate(curMat);
                }
            }
            node = node->next;
        } while (node != 0);
    } while (depth != 0);
}
