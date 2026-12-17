/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044a250..0x0044a3bf (367 B code, 368 B span)
 * - TU: GAME / TU 24 | direct callers: 7
 * - Function: void __fastcall t_44a250(S44a3d0 *ctx, int grp)  (ecx=ctx, edx=grp)
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0
 *
 * Semantics:
 * - tbl = g_00a2fb4c[grp*3], src = g_00a2fb7c[grp*3].
 * - Both tbl[0] and g_00a2fb4c[0] must be non-null.
 * - Count leading non-null entries of the global table (nA) and of tbl (nB).
 * - If nA == nB, for each canonical slot walk tbl looking for a slot with the
 *   same f07; when the context node at slots2c[f07] exists, copy src[k] into
 *   the node, mirror f10/f06 from canonical into the slot, link node->inner,
 *   and set/clear bit 1 of slot->f05 according to slot->f04.
 * - Then fn_44a3d0(ctx), unconditionally fn_40bb70(ctx), normalise f305/f306,
 *   fn_409ca0(ctx, 20|0), set flag 0x1000, fn_40bd30(ctx), global |= 2.
 */

typedef struct SlotItem {
    unsigned char pad0[4];
    unsigned char f04;
    unsigned char f05;
    unsigned char f06;
    unsigned char f07;
    unsigned char pad08[8];
    int f10;
    int f14;
} SlotItem;

typedef struct S44a3d0_Node {
    unsigned char pad0[0x10];
    int f10;
    int f14;
    unsigned char pad18[0x20];
    SlotItem *inner;              /* 0x38 */
} S44a3d0_Node;

typedef struct S44a3d0 {
    unsigned char pad0[0x2c];
    S44a3d0_Node *slots2c[3];     /* 0x2c */
    unsigned char pad38[0x214];
    unsigned int flags24c;        /* 0x24c */
    unsigned char pad250[0xb5];
    unsigned char f305;           /* 0x305 */
    unsigned char f306;           /* 0x306 */
} S44a3d0;

typedef struct SrcPair {
    int a;
    int b;
} SrcPair;

extern SlotItem *g_00a2fb4c[9];
extern SrcPair g_00a2fb7c[9];
extern unsigned short g_00a68fc4;

extern void __fastcall fn_409ca0(void *obj, int data);
extern void __fastcall fn_40bb70(void *p);
extern void __fastcall fn_40bd30(void *p);
extern void __fastcall fn_44a3d0(S44a3d0 *p);

void __fastcall t_44a250(S44a3d0 *ctx, int grp)
{
    SlotItem **tbl;
    SlotItem **p;
    SrcPair *src;
    S44a3d0_Node *node;
    SlotItem *dst;
    int nA, nB, i, k, f07;

    tbl = &g_00a2fb4c[grp * 3];
    src = &g_00a2fb7c[grp * 3];
    if (tbl[0] == 0)
        return;
    if (g_00a2fb4c[0] == 0)
        return;

    nA = 0;
    for (p = &g_00a2fb4c[0]; (int)p < (int)&g_00a2fb4c[3]; p++) {
        if (*p == 0)
            break;
        nA++;
    }

    nB = 0;
    p = tbl;
    while (nB < 3) {
        if (*p == 0)
            break;
        nB++;
        p++;
    }

    if (nA == nB) {
        if (nB > 0) {
            SlotItem **base;
            for (base = &g_00a2fb4c[0], i = nB; i != 0; i--, base++) {
                f07 = (*base)->f07;
                p = tbl;
                k = 0;
                do {
                    dst = *p;
                    if (dst->f07 != f07) {
                        k++;
                        p++;
                        continue;
                    }
                    node = ctx->slots2c[f07];
                    if (node == 0) {
                        k++;
                        p++;
                        continue;
                    }
                    dst = tbl[k];
                    node->f10 = src[k].a;
                    node->f14 = src[k].b;
                    dst->f10 = (*base)->f10;
                    dst->f06 = (*base)->f06;
                    node->inner = dst;
                    if (dst->f04 != 0)
                        dst->f05 |= 2;
                    else
                        dst->f05 &= 0xFD;
                    break;
                } while (k < nB);
            }
        }
        fn_44a3d0(ctx);
    }

    fn_40bb70(ctx);
    if (ctx->f305 == 20) {
        ctx->f306 = 20;
        ctx->f305 = 20;
        fn_409ca0(ctx, 20);
    } else {
        ctx->f306 = 0;
        ctx->f305 = 0;
        fn_409ca0(ctx, 0);
    }
    ctx->flags24c |= 0x1000;
    fn_40bd30(ctx);
    g_00a68fc4 |= 2;
}
