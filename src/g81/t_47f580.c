/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0047f580 (1584 B, TU 81), MSVC 5.0 SP3 /Gr /O2.
 * Decodes 3 or 4 command vertices, projects their texture coordinates,
 * merges/clips them, appends a render item at g_008adf00 and 0x3c-byte
 * vertices at g_007bdf00.  Returns 1 when emitted, 0 on every reject path.
 * __fastcall(cmd=ecx, count=edx, stackArg on stack), ret 4.
 */
#include <stdio.h>

typedef unsigned char u8;
typedef unsigned short u16;

/* 0xc-byte vertex record embedded in the command. */
typedef struct Vtx {
    u8 r;                   /* +0x00 */
    u8 g;                   /* +0x01 */
    u8 b;                   /* +0x02 */
    u8 flags;               /* +0x03 */
    int pos;                /* +0x04 */
    u8 x;                   /* +0x08 */
    u8 y;                   /* +0x09 */
    u16 index;              /* +0x0a */
} Vtx;

typedef struct Cmd {
    int field00;            /* +0x00 */
    Vtx v[4];               /* +0x04 */
} Cmd;

/* Decoded vertex reached through the XOR-obfuscated position pointers. */
typedef struct Slot {
    float x;                /* +0x00 */
    float y;                /* +0x04 */
    float z;                /* +0x08 */
    int pad0c[2];           /* +0x0c */
    float f14;              /* +0x14 */
    float u;                /* +0x18 */
    float v;                /* +0x1c */
    int f20;                /* +0x20 */
    u8 r;                   /* +0x24 */
    u8 g;                   /* +0x25 */
    u8 b;                   /* +0x26 */
    u8 pad27;               /* +0x27 */
} Slot;

/* 0x3c-byte projected vertex appended at g_007bdf00. */
typedef struct OutVtx {
    float x;                /* +0x00 */
    float y;                /* +0x04 */
    float w;                /* +0x08 */
    float r;                /* +0x0c */
    float g;                /* +0x10 */
    float b;                /* +0x14 */
    float s0;               /* +0x18 */
    float alpha;            /* +0x1c */
    float s1;               /* +0x20 */
    float t0;               /* +0x24 */
    float t1;               /* +0x28 */
    float t2;               /* +0x2c */
    int pad30[3];           /* +0x30 */
} OutVtx;

/* 0x14-byte render item appended at g_008adf00. */
typedef struct Item {
    int f00;                /* +0x00 */
    int flags;              /* +0x04 */
    int f08;                /* +0x08 */
    int count;              /* +0x0c */
    int base_idx;           /* +0x10 */
} Item;

/* 0x14-byte scratch record filled by fn_47b1d0. */
typedef struct Out {
    int f00;
    int f04;
    int f08;
    int count;
    int f10;
} Out;

typedef int (__stdcall *MergeFn)(int);

extern int g_004b5c70;
extern int g_004b5c74;
extern unsigned int g_004b5c80;
extern unsigned int g_0051057c;
extern unsigned int g_00510580;
extern MergeFn g_007bce50;
extern float g_008d0f00;
extern int g_008d0f04;
extern int g_008d0f08;
extern OutVtx g_007bdf00[];
extern Item g_008adf00[];

extern const float g_004aa5f0;
extern const float g_004aa5f4;
extern const float g_004aa600;
extern const float g_004aa604;
extern volatile float g_004c0690;

extern int __fastcall fn_478e30(int a, int b, int *p1, int *p2, int *p3,
                                 int arg4);
extern int __fastcall fn_477a70(int index, int param, int x, int y);
extern int __fastcall fn_47a310(MergeFn merge, Slot **arr, int n, float thr);
extern int __fastcall fn_47b1d0(void *param1, void *param2, Slot **arr,
                                 int count, Out *outBuf);
extern float __fastcall fn_47eea0(float x);
extern int __stdcall fn_479c50(int x);
extern int __stdcall fn_47a8e0(int x);

static __inline float glide_snap(float v)
{
    float a = v;
    g_008d0f00 = a + g_004c0690;
    a = g_008d0f00;
    return a - g_004c0690;
}

int __fastcall t_47f580(Cmd *cmd, int count, int stackArg)
{
    int nBelow;
    Slot *v;
    u8 g, r, b;
    int t14;
    int dim;
    int baseY;
    int baseX;
    int flags;
    int tex;
    u8 alpha;
    int orMask;
    float zScale;
    int andMask;
    float zOverride;
    Slot *pts[20];
    Out outbuf[40];
    int d;

    andMask = -1;
    orMask = 0;
    alpha = 0xff;
    dim = 0xff;
    flags = 0;
    zScale = 1.0f;

    if (count < 3)
        return 0;

    if (g_004b5c80 == 0x100) {
        baseX = cmd->v[0].x;
        baseY = cmd->v[0].y;
    } else {
        baseX = g_0051057c;
        baseY = g_00510580;
        zScale = 0.001f;
    }
    d = !(cmd->v[0].flags & 2) ? -1 : ((cmd->v[1].index >> 5) & 3);
    tex = fn_478e30(cmd->v[1].index, cmd->v[0].index, &baseX, &baseY, &dim, d);
    if (fn_477a70(cmd->v[1].index, cmd->v[0].index, baseX, baseY) != 0)
        flags = 0x20;

    pts[0] = (Slot *)(cmd->v[0].pos ^ 0xa5a5a5a5u);
    pts[1] = (Slot *)(cmd->v[1].pos ^ 0xa5a5a5a5u);
    if (count == 3) {
        pts[2] = (Slot *)(cmd->v[2].pos ^ 0xa5a5a5a5u);
    } else {
        pts[3] = (Slot *)(cmd->v[2].pos ^ 0xa5a5a5a5u);
        pts[2] = (Slot *)(cmd->v[3].pos ^ 0xa5a5a5a5u);
    }

    b = cmd->v[0].b;
    g = cmd->v[0].g;
    r = cmd->v[0].r;
    v = pts[0];
    v->r = r;
    v->g = g;
    v->b = b;
    b = cmd->v[1].b;
    g = cmd->v[1].g;
    r = cmd->v[1].r;
    v = pts[1];
    v->r = r;
    v->g = g;
    v->b = b;
    if (count == 3) {
        b = cmd->v[2].b;
        g = cmd->v[2].g;
        r = cmd->v[2].r;
        v = pts[2];
        v->r = r;
        v->g = g;
        v->b = b;
    } else {
        {
            u8 tb = cmd->v[3].b, tg = cmd->v[3].g;

            v = pts[2];
            v->r = cmd->v[3].r;
            v->g = tg;
            v->b = tb;
        }
        {
            u8 tb = cmd->v[2].b, tg = cmd->v[2].g;

            v = pts[3];
            v->r = cmd->v[2].r;
            v->g = tg;
            v->b = tb;
        }
    }

    t14 = cmd->v[0].x - baseX;
    pts[0]->u = (t14 - g_004aa600) * g_004aa604 / dim;
    t14 = cmd->v[0].y - baseY;
    pts[0]->v = (t14 - g_004aa600) * g_004aa604 / dim;
    t14 = cmd->v[1].x - baseX;
    pts[1]->u = (t14 - g_004aa600) * g_004aa604 / dim;
    t14 = cmd->v[1].y - baseY;
    pts[1]->v = (t14 - g_004aa600) * g_004aa604 / dim;
    if (count == 3) {
        t14 = cmd->v[2].x - baseX;
        pts[2]->u = (t14 - g_004aa600) * g_004aa604 / dim;
        t14 = cmd->v[2].y - baseY;
        pts[2]->v = (t14 - g_004aa600) * g_004aa604 / dim;
    } else {
        t14 = cmd->v[3].x - baseX;
        pts[2]->u = (t14 - g_004aa600) * g_004aa604 / dim;
        t14 = cmd->v[3].y - baseY;
        pts[2]->v = (t14 - g_004aa600) * g_004aa604 / dim;
        t14 = cmd->v[2].x - baseX;
        pts[3]->u = (t14 - g_004aa600) * g_004aa604 / dim;
        t14 = cmd->v[2].y - baseY;
        pts[3]->v = (t14 - g_004aa600) * g_004aa604 / dim;
    }

    d = 0;
    if (pts[0]->z == g_004aa5f0) {
        d = 1;
        zOverride = fn_47eea0((float)stackArg);
    }

    nBelow = 0;
    if (count > 0) {
        Slot **p = pts;
        int n = count;

        do {
            if (!((*p)->f14 > g_004aa5f4))
                nBelow++;
            p++;
        } while (--n);
    }
    if (nBelow == count)
        return 0;
    if (nBelow != 0)
        count = fn_47a310(fn_479c50, pts, count, 0.5f);

    if (count > 0) {
        Slot **p = pts;
        int n = count;

        do {
            int f = (*p)->f20;

            andMask &= f;
            orMask |= f;
            p++;
        } while (--n);
    }
    if (andMask != 0)
        return 0;

    if (orMask != 0) {
        g_007bce50 = fn_47a8e0;
        count = fn_47b1d0((void *)g_004b5c70, (void *)g_004b5c74, pts, count,
                          outbuf);
        if (count < 3)
            return 0;
    }

    {
        Item *out = &g_008adf00[g_008d0f08++];

        out->base_idx = g_008d0f04;
        out->count = count;
        out->flags = flags | 0x41;
        out->f00 = tex;

        if (cmd->v[0].flags & 2) {
            switch ((cmd->v[1].index >> 5) & 3) {
            case 0:
                out->flags |= 2;
                alpha = 0x80;
                break;
            case 1:
                out->flags |= 4;
                break;
            case 2:
                out->flags |= 8;
                break;
            case 3:
                out->flags |= 0x10;
                alpha = 0x80;
                break;
            }
        }
    }

    if (count > 0) {
        Slot **p = pts;
        int n = count;

        do {
            float z;

            v = *p;
            g_007bdf00[g_008d0f04].x = glide_snap(v->x);
            g_007bdf00[g_008d0f04].y = glide_snap(v->y);
            if (d != 0)
                z = zOverride;
            else
                z = v->z * zScale;
            g_007bdf00[g_008d0f04].s0 = z;
            g_007bdf00[g_008d0f04].s1 = z;
            g_007bdf00[g_008d0f04].w = z;
            g_007bdf00[g_008d0f04].t0 = v->u * z;
            g_007bdf00[g_008d0f04].t1 = v->v * z;
            g_007bdf00[g_008d0f04].t2 = z;
            g_007bdf00[g_008d0f04].alpha = (float)alpha;
            g_007bdf00[g_008d0f04].r = (float)v->r;
            g_007bdf00[g_008d0f04].g = (float)v->g;
            g_007bdf00[g_008d0f04].b = (float)v->b;
            g_008d0f04++;
            p++;
        } while (--n);
    }

    return 1;
}
