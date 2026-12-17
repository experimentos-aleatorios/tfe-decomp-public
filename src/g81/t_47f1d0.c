#include <windows.h>
#include <string.h>
#include <limits.h>

/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047f1d0..0x0047f580 (931 B code / 944 B span), TU 81.
 * - Calling convention: __fastcall(Packet *pkt, int count, int arg), ret 0x4.
 * - Decodes 3 or 4 XOR-obfuscated vertex pointers into a 20-slot clipping array,
 *   copies their RGB colours, resolves the optional shared W override via
 *   fn_47eea0, clips against the near plane (alpha > 0.5f) and screen frustum
 *   via fn_47a310 / fn_47b1d0, emits a 20-byte Item20 entry in g_008adf00[],
 *   and appends 60-byte Glide-snapped Vertex60 records in g_007bdf00[].
 * - Emits authentic 8 B .rdata (10.0f, 0.5f) @ 0x004AA5F0..0x004AA5F8.
 * - Approved TU-81 Glide snap bias: extern volatile float g_004c0690 (786432.0f
 *   in writable .data); g_008d0f00 is non-volatile (see docs/HELD_BACK.md s2A).
 */

#define KEY 0xa5a5a5a5u

typedef struct Packet {
    int f00;
    unsigned char r0, g0, b0, flags0;
    unsigned int p0;
    unsigned char r1, g1, b1, flags1;
    unsigned int p1;
    unsigned char r2, g2, b2, flags2;
    unsigned int p2;
    unsigned char r3, g3, b3, flags3;
    unsigned int p3;
} Packet;

typedef struct Obj {
    float x, y, z;
    int f0c;
    int f10;
    float alpha;
    float f18;
    float f1c;
    unsigned int mask20;
    unsigned char b24, b25, b26, pad27;
} Obj;

typedef struct Vertex60 {
    float x, y, z;
    float r, g, b;
    float s0, alpha, s1;
    int pad[6];
} Vertex60;

typedef struct Item20 {
    int field_0;
    int flags;
    int field_8;
    int count;
    int base_idx;
} Item20;

static const float k_z_sentinel = 10.0f;

extern volatile float g_004c0690;
extern int g_004b5c70;
extern int g_004b5c74;
extern void (*g_007bce50)(void);
extern Vertex60 g_007bdf00[];
extern Item20 g_008adf00[];
extern float g_008d0f00;
extern int g_008d0f04;
extern int g_008d0f08;

extern float __fastcall fn_47eea0(float x);
extern int __fastcall fn_47a310(void *merge, void **arr, int n, float thr);
extern int __fastcall fn_47b1d0(int p1, int p2, void **arr, int count, void *outBuf);
extern void fn_479c50(void);
extern void fn_47b010(void);

static __inline float glide_snap(float v)
{
    float a = v;
    g_008d0f00 = a + g_004c0690;
    a = g_008d0f00;
    return a - g_004c0690;
}

int __fastcall t_47f1d0(Packet *pkt, int count, int arg)
{
    Obj *objs[20];
    char outbuf[0x320];
    int hasW;
    Obj *s;
    Obj **p;
    int n;
    int hitCount;
    Item20 *e;
    int vi;
    unsigned char r, g, b;
    float val;
    float w;
    unsigned char color;
    int andMask;
    int orMask;

    orMask = -1;
    andMask = 0;
    if (count < 3)
        return 0;

    objs[0] = (Obj *)(pkt->p0 ^ KEY);
    objs[1] = (Obj *)(pkt->p1 ^ KEY);
    if (count == 3) {
        objs[2] = (Obj *)(pkt->p2 ^ KEY);
    } else {
        objs[3] = (Obj *)(pkt->p2 ^ KEY);
        objs[2] = (Obj *)(pkt->p3 ^ KEY);
    }

    b = pkt->b0; g = pkt->g0; r = pkt->r0;
    s = objs[0];
    s->b24 = r; s->b25 = g; s->b26 = b;
    b = pkt->b1; g = pkt->g1; r = pkt->r1;
    s = objs[1];
    s->b24 = r; s->b25 = g; s->b26 = b;
    if (count == 3) {
        b = pkt->b2; g = pkt->g2; r = pkt->r2;
        s = objs[2];
        s->b24 = r; s->b25 = g; s->b26 = b;
    } else {
        b = pkt->b3; g = pkt->g3; r = pkt->r3;
        s = objs[2];
        s->b24 = r; s->b25 = g; s->b26 = b;
        b = pkt->b2; g = pkt->g2; r = pkt->r2;
        s = objs[3];
        s->b24 = r; s->b25 = g; s->b26 = b;
    }

    hasW = 0;
    if (objs[0]->z == k_z_sentinel) {
        hasW = 1;
        w = fn_47eea0((float)arg);
    }

    hitCount = 0;
    if (count > 0) {
        p = &objs[0];
        n = count;
        do {
            if (!((*p)->alpha > 0.5f))
                hitCount++;
            p++;
        } while (--n);
    }
    if (hitCount == count)
        return 0;
    if (hitCount != 0)
        count = fn_47a310(fn_479c50, (void **)objs, count, 0.5f);

    if (count > 0) {
        p = objs;
        n = count;
        do {
            unsigned int m = (*p)->mask20;

            orMask &= m;
            andMask |= m;
            p++;
        } while (--n);
    }
    if (orMask != 0)
        return 0;
    if (andMask != 0) {
        if (count > 0) {
            p = objs;
            n = count;
            do {
                s = *p++;
                s->f18 = (float)((double)s->f18 * (double)s->z);
                s->f1c = (float)((double)s->f1c * (double)s->z);
            } while (--n);
        }
        g_007bce50 = fn_47b010;
        count = fn_47b1d0(g_004b5c70, g_004b5c74, (void **)objs, count, outbuf);
        if (count < 3)
            return 0;
        if (count > 0) {
            p = objs;
            n = count;
            do {
                s = *p++;
                s->f18 /= s->z;
                s->f1c /= s->z;
            } while (--n);
        }
    }

    e = &g_008adf00[g_008d0f08++];
    e->base_idx = g_008d0f04;
    e->count = count;
    e->flags = 0x40;
    e->field_0 = 0xFFFFFF01;
    if (pkt->flags0 & 2)
        e->flags = 0x42;
    if (e->flags & 2)
        color = 0x80;
    else
        color = 0xFF;
    if (count > 0) {
        p = objs;
        n = count;
        do {
            s = *p;
            vi = g_008d0f04;
            g_007bdf00[vi].x = glide_snap(s->x);
            g_007bdf00[vi].y = glide_snap(s->y);
            val = hasW ? w : s->z;
            g_007bdf00[vi].s0 = val;
            g_007bdf00[vi].s1 = val;
            g_007bdf00[vi].z = val;
            g_007bdf00[vi].r = (float)s->b24;
            g_007bdf00[vi].g = (float)s->b25;
            g_007bdf00[vi].b = (float)s->b26;
            g_007bdf00[vi].alpha = (float)color;
            p++;
            g_008d0f04++;
        } while (--n);
    }
    return 1;
}
