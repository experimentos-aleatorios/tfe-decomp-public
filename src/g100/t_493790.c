/*
 * PORT NOTES:
 * - Reconstructs PC.EXE VA 0x00493790 (229 B, TU 100, GAME).
 * - Signature: void __fastcall t_493790(Ctx *ctx, int idx)
  * EXTRA_FLAGS: /nologo /Gr /O2 /Op /c
 */
typedef unsigned char u8;

typedef struct NodeA {
    struct NodeA *next; /* +0x00 */
    int a;              /* +0x04 */
    int b;              /* +0x08 */
} NodeA;

typedef struct NodeB {
    u8 pad00[0x28];
    int flag28;                         /* +0x28 */
    struct NodeB *next;                 /* +0x2C */
    u8 field30[8];                      /* +0x30 */
    void (__fastcall *cb)(void *ctx, void *arg); /* +0x38 */
} NodeB;

typedef struct VObj {
    void (__fastcall *vfunc0)(void *ctx); /* +0x00 */
    u8 pad04[0x10];
    int errCode;  /* +0x14 */
    int errVal;   /* +0x18 */
} VObj;

typedef struct Sub {
    u8 pad00[0x30];
    NodeA *arr30[2]; /* +0x30 */
    NodeA *arr38[2]; /* +0x38 */
    NodeB *list40;   /* +0x40 */
    NodeB *list44;   /* +0x44 */
    int field48;     /* +0x48 */
} Sub;

typedef struct Ctx {
    VObj *obj0; /* +0x00 */
    Sub *sub;   /* +0x04 */
} Ctx;

extern void __fastcall fn_496860(void *ctx, void *node, int size);

void __fastcall t_493790(Ctx *ctx, int idx)
{
    Sub *sub;
    NodeA *na;
    NodeB *nb;
    int size;

    sub = ctx->sub;
    if (idx < 0 || idx >= 2) {
        ctx->obj0->errCode = 12;
        ctx->obj0->errVal = idx;
        ctx->obj0->vfunc0(ctx);
    }

    if (idx == 1) {
        nb = sub->list40;
        while (nb != 0) {
            if (nb->flag28 != 0) {
                nb->flag28 = 0;
                nb->cb(ctx, nb->field30);
            }
            nb = nb->next;
        }

        nb = sub->list44;
        sub->list40 = 0;
        while (nb != 0) {
            if (nb->flag28 != 0) {
                nb->flag28 = 0;
                nb->cb(ctx, nb->field30);
            }
            nb = nb->next;
        }
        sub->list44 = 0;
    }

    na = sub->arr38[idx];
    sub->arr38[idx] = 0;
    while (na != 0) {
        NodeA *next;
        next = na->next;
        size = na->b + na->a + 12;
        fn_496860(ctx, na, size);
        sub->field48 -= size;
        na = next;
    }

    na = sub->arr30[idx];
    sub->arr30[idx] = 0;
    while (na != 0) {
        NodeA *next;
        next = na->next;
        size = na->b + na->a + 12;
        fn_496860(ctx, na, size);
        sub->field48 -= size;
        na = next;
    }
}