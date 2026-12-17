/*
 * probes/r_493240/cand.c -- Clean C reconstruction of 0x00493240
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493240..0x004932d1 (402 B code / 416 B span, TU 100, GAME).
 * - Semantics: Budget pass over two display lists held by the manager
 *   (ctx->manager).  Each list entry carries a width, a height and a depth.
 *   The pass totals the depths (height*depth, x128 for the second list) and the
 *   widths (width*height, likewise x128), asks the texture allocator how much
 *   room is left (fn_496870) and derives a scale factor.  Every unbuilt entry of
 *   both lists is then (re)built: its texture may be resized to the scale
 *   (fn_496880), the sprite is refreshed (fn_493000 / fn_4930b0) and the
 *   bookkeeping fields are reset.
 * - Inputs: ctx (ecx) only.
 * - Globals/structs: none; all state lives behind ctx->manager.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Item Item;

typedef struct Obj {
    void (*vfn0)(void);   /* 0x00 */
    void (*vfn4)(void);   /* 0x04 */
    void (*vfn8)(void);   /* 0x08 */
    void *field0C;        /* 0x0C */
} Obj;

struct Item {
    int value;            /* 0x00 - sprite handle, 0 while not built */
    unsigned int width;   /* 0x04 */
    unsigned int height;  /* 0x08 */
    unsigned int depth;   /* 0x0C */
    int alloc;            /* 0x10 - size of the allocated texture */
    int flag14;           /* 0x14 */
    int flag18;           /* 0x18 */
    int flag1C;           /* 0x1C */
    int field20;          /* 0x20 */
    int flag24;           /* 0x24 */
    int flag28;           /* 0x28 - set once the item has been rebuilt */
    Item *link;           /* 0x2C - next item of the list */
    Obj obj;              /* 0x30 - texture description */
};

typedef struct Manager {
    unsigned char pad00[0x40];
    Item *listA;          /* 0x40 - first display list */
    Item *listB;          /* 0x44 - second display list (128x scaled) */
    int maxSize;          /* 0x48 */
    int flag4C;           /* 0x4C */
} Manager;

typedef struct Ctx {
    void (**vtable)(void);
    Manager *manager;     /* 0x04 */
} Ctx;

extern int __fastcall fn_496870(Ctx *ctx, int total, int need, int maxSize);
extern void __fastcall fn_496880(Ctx *ctx, Obj *obj, int size);
extern int __fastcall fn_493000(Ctx *ctx, int mode, int height, int alloc);
extern int __fastcall fn_4930b0(Ctx *ctx, int mode, int height, int alloc);

void __fastcall t_493240(Ctx *ctx)
{
    Manager *mgr;
    Item *item;
    int total;
    int need;
    int avail;
    int scale;
    int pages;

    mgr = ctx->manager;

    total = 0;
    need = 0;

    for (item = mgr->listA; item != 0; item = item->link) {
        if (item->value == 0) {
            total += item->height * item->depth;
            need += item->width * item->height;
        }
    }

    for (item = mgr->listB; item != 0; item = item->link) {
        if (item->value == 0) {
            total += (item->height * item->depth) << 7;
            need += (item->width * item->height) << 7;
        }
    }

    if (total <= 0) {
        return;
    }

    avail = fn_496870(ctx, total, need, mgr->maxSize);

    if (avail >= need) {
        scale = 1000000000;
    } else {
        scale = avail / total;
        if (scale <= 0) {
            scale = 1;
        }
    }

    for (item = mgr->listA; item != 0; item = item->link) {
        if (item->value == 0) {
            pages = (item->width - 1) / item->depth + 1;
            if (pages <= scale) {
                item->alloc = item->width;
            } else {
                item->alloc = scale * item->depth;
                fn_496880(ctx, &item->obj, item->height * item->width);
                item->flag28 = 1;
            }
            item->value = fn_493000(ctx, 1, item->height, item->alloc);
            item->flag14 = mgr->flag4C;
            item->flag18 = 0;
            item->flag1C = 0;
            item->flag24 = 0;
        }
    }

    for (item = mgr->listB; item != 0; item = item->link) {
        if (item->value == 0) {
            pages = (item->width - 1) / item->depth + 1;
            if (pages <= scale) {
                item->alloc = item->width;
            } else {
                item->alloc = scale * item->depth;
                fn_496880(ctx, &item->obj, (item->height * item->width) << 7);
                item->flag28 = 1;
            }
            item->value = fn_4930b0(ctx, 1, item->height, item->alloc);
            item->flag14 = mgr->flag4C;
            item->flag18 = 0;
            item->flag1C = 0;
            item->flag24 = 0;
        }
    }
}
