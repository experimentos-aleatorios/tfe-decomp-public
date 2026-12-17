/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040be20..0x0040c1d0 (934 B code / 944 B span), TU 0 (g00).
 * - Semantics: Walks a linked chain of up to 16 scene-graph nodes onto a local
 *   stack, temporarily zeroes the root node's offset vector, accumulates the
 *   world transform matrix and translation via PS1-style GTE matrix calls
 *   (fn_40c1d0, fn_40bd90, fn_44e690 / fn_44e6c0), restores the root vector,
 *   and writes the scaled world position (x >> 2, y * 4, z >> 2) to out[0..2].
 * - Calling convention: void __fastcall t_40be20(Ctx *ctx, Node *node, int *out), ret 4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stddef.h>

typedef struct SVector {
    short vx, vy, vz, pad;
} SVector;

typedef struct Vec3s {
    short x, y, z;
} Vec3s;

typedef struct Mat3x3s {
    short m00, m01, m02;
    short m10, m11, m12;
    short m20, m21, m22;
} Mat3x3s;

typedef struct MATRIX {
    Mat3x3s buf;                /* 0x00 */
    int v24, v28, v2c;          /* 0x14 */
} MATRIX;

typedef struct CameraProj {
    short x, y, z;
    short pad;
    int rx, ry, rz;
} CameraProj;

typedef struct Node {
    struct Node *next;
    struct Node *f04;
    int f08;
    int f0c;
    SVector vec;
    unsigned char pad18[0x2e];
    unsigned char f46;
} Node;

typedef struct Ctx {
    unsigned char pad00[0x20];
    Node *edi;
    unsigned char pad24[0xca];
    short arr[1];
    unsigned char padf0[0x215];
    unsigned char f305;
} Ctx;

typedef struct StackEnt {
    MATRIX *mat;
    void *mat2;
    Node *node;
} StackEnt;

extern Mat3x3s g_00546bd8;
extern SVector g_00546b60;
extern CameraProj g_00546b7c;
extern int g_00546c38;
extern int g_00546c3c;
extern int g_00546c40;

void __fastcall fn_40bd90(Mat3x3s *m, Vec3s *v, int *out);
void __fastcall fn_40c1d0(short src[3][3], short dst[3][3]);
void __fastcall fn_44e690(Node *obj, void *param);
void __fastcall fn_44e6c0(Node *obj, void *param);

void __fastcall t_40be20(Ctx *ctx, Node *node, int *out)
{
    MATRIX core;
    SVector saved;
    int flag;
    Ctx *ctxSave;
    MATRIX callbuf;
    StackEnt arr[16];
    Node *cur;
    Node *o = ctx->edi;
    int count;
    StackEnt *fp;

    ctxSave = ctx;
    if (node == 0) {
        out[0] = out[1] = out[2] = 0;
        return;
    }

    flag = (node->f46 ? ctx->arr[node->f46] : 0) & 0x20;

    core.buf.m00 = 0x1000; core.buf.m01 = 0; core.buf.m02 = 0;
    core.buf.m10 = 0; core.buf.m11 = 0x1000; core.buf.m12 = 0;
    core.buf.m20 = 0; core.buf.m21 = 0; core.buf.m22 = 0x1000;
    core.v24 = core.v28 = core.v2c = 0;

    fn_40c1d0((short (*)[3])&core.buf, (short (*)[3])&g_00546bd8);
    g_00546c38 = core.v24;
    g_00546c3c = core.v28;
    g_00546c40 = core.v2c;

    cur = node->next;
    arr[0].node = node;
    if (cur == 0) {
        count = 1;
    } else {
        count = 1;
        fp = &arr[1];
        do {
            fp->node = cur;
            cur = cur->next;
            count++;
            fp++;
        } while (cur != 0);
    }

    saved.vx = o->vec.vx;
    saved.vy = o->vec.vy;
    saved.vz = o->vec.vz;
    o->vec.vx = o->vec.vy = o->vec.vz = 0;

    while (count != 0) {
        cur = arr[--count].node;

        g_00546b60 = cur->vec;
        fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b60, &g_00546b7c.rx);

        g_00546b7c.rx += g_00546c38;
        g_00546b7c.ry += g_00546c3c;
        g_00546b7c.rz += g_00546c40;
        core.v24 = g_00546b7c.rx;
        core.v28 = g_00546b7c.ry;
        core.v2c = g_00546b7c.rz;

        if (cur != o && (cur != o->f04 || ctxSave->f305 != 9)
            && (short)flag != 0)
            fn_44e6c0(cur, &callbuf);
        else
            fn_44e690(cur, &callbuf);

        fn_40c1d0((short (*)[3])&core.buf, (short (*)[3])&g_00546bd8);
        g_00546c38 = core.v24;
        g_00546c3c = core.v28;
        g_00546c40 = core.v2c;

        g_00546b7c.x = callbuf.buf.m00;
        g_00546b7c.y = callbuf.buf.m10;
        g_00546b7c.z = callbuf.buf.m20;
        fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b7c, &g_00546b7c.rx);
        core.buf.m00 = (short)g_00546b7c.rx;
        core.buf.m10 = (short)g_00546b7c.ry;
        core.buf.m20 = (short)g_00546b7c.rz;

        g_00546b7c.x = callbuf.buf.m01;
        g_00546b7c.y = callbuf.buf.m11;
        g_00546b7c.z = callbuf.buf.m21;
        fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b7c, &g_00546b7c.rx);
        core.buf.m01 = (short)g_00546b7c.rx;
        core.buf.m11 = (short)g_00546b7c.ry;
        core.buf.m21 = (short)g_00546b7c.rz;

        g_00546b7c.x = callbuf.buf.m02;
        g_00546b7c.y = callbuf.buf.m12;
        g_00546b7c.z = callbuf.buf.m22;
        fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b7c, &g_00546b7c.rx);
        g_00546b7c.x = (short)g_00546b7c.rx;
        g_00546b7c.y = (short)g_00546b7c.ry;
        g_00546b7c.z = (short)g_00546b7c.rz;
        core.buf.m02 = g_00546b7c.x;
        core.buf.m12 = g_00546b7c.y;
        core.buf.m22 = g_00546b7c.z;

        g_00546bd8 = core.buf;
        g_00546c38 = core.v24;
        g_00546c3c = core.v28;
        g_00546c40 = core.v2c;
    }

    o->vec.vx = saved.vx;
    o->vec.vy = saved.vy;
    o->vec.vz = saved.vz;
    out[0] = core.v24 >> 2;
    out[1] = core.v28 * 4;
    out[2] = core.v2c >> 2;
}
