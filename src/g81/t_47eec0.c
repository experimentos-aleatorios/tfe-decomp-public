/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047eec0..0x0047f1d0 (779 B code / 784 B span), TU 81 (g81).
 * - Sibling-structured after verified t_47f1d0 in this TU: same Packet/Obj/
 *   Vertex60/Item20 types, declaration order and loop idioms, adapted to this
 *   function's semantics (header bytes halved into vertex colours, flags = 0).
 * - Calling convention: int __fastcall t_47eec0(Packet *pkt, int count,
 *   int arg), ret 0x4 (one stack arg).
 * - Decodes 3 or 4 XOR-obfuscated node pointers, resolves the optional
 *   shared W override via fn_47eea0, clips via fn_47a310 / fn_47b1d0,
 *   emits a 20-byte Item20 batch entry and 60-byte Glide-snapped
 *   Vertex60 records.
 * - Approved TU-81 Glide snap bias: extern volatile float g_004c0690 (786432.0f
 *   in writable .data); g_008d0f00 is non-volatile (see docs/HELD_BACK.md s2A).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
#include <stddef.h>

#define KEY 0xa5a5a5a5u

typedef struct Packet {
    int f00;
    unsigned char r0, g0, b0, flags0;
    unsigned int p0;
    unsigned int p1;
    unsigned int p2;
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

extern const float g_004aa5f0;
extern const float g_004aa5f4;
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
extern void fn_47a100(void);
extern void fn_47b010(void);

static __inline float glide_snap(float v)
{
    float a = v;
    g_008d0f00 = a + g_004c0690;
    a = g_008d0f00;
    return a - g_004c0690;
}

int __fastcall t_47eec0(Packet *pkt, int count, int arg)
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

    hasW = 0;
    s = objs[0];
    if (s->z == g_004aa5f0) {
        hasW = 1;
        w = fn_47eea0((float)arg);
    }

    hitCount = 0;
    if (count > 0) {
        p = &objs[0];
        n = count;
        do {
            if (!((*p)->alpha > g_004aa5f4))
                hitCount++;
            p++;
        } while (--n);
    }
    if (hitCount == count)
        return 0;
    if (hitCount != 0)
        count = fn_47a310(fn_47a100, (void **)objs, count, 0.5f);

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
    e->flags = 0;
    e->field_0 = 0xFFFFFF01;

    r = (unsigned char)(pkt->r0 >> 1);
    g = (unsigned char)(pkt->g0 >> 1);
    b = (unsigned char)(pkt->b0 >> 1);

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
            g_007bdf00[vi].r = (float)r;
            g_007bdf00[vi].g = (float)g;
            g_007bdf00[vi].b = (float)b;
            g_007bdf00[vi].alpha = 255.0f;
            g_008d0f04++;
            p++;
        } while (--n);
    }
    return 1;
}
