/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044de80..0x0044def4 (117 B code / 128 B span, TU 25, GAME).
 * - Semantics: If obj->next exists, gate on ctx flags/owner or ctx->field00->field08
 *   chain, then iterate desc->count entries, calling fn_44dda0 for each.
 * - Caller: 1 direct caller. Callee: fn_44dda0 (0x0044dda0), __fastcall.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj38 {
    unsigned char pad0[6];
    unsigned char count;
    unsigned char pad7[9];
    char *entries;
} Obj38;

typedef struct Obj3C {
    unsigned char pad0[0x0C];
    unsigned short word0C;
    unsigned char pad0E[0x0A];
    char field18[1];
    unsigned char pad19[0x1F];
    Obj38 *desc;
    struct Obj3C *next;
} Obj3C;

typedef struct Ctx08 {
    void **field00;
    unsigned char pad04[0x1D];
    unsigned char field21;
} Ctx08;

typedef struct Ctx00 {
    unsigned char pad0[8];
    Ctx08 *field08;
} Ctx00;

typedef struct Ctx {
    Ctx00 *field00;
    Obj3C *owner;
    unsigned char pad08[0x20];
    unsigned int flags;
} Ctx;

extern void __fastcall fn_44dda0(Ctx *ctx, void *field18, void *entry, Obj3C *obj, short word0C);

void __fastcall t_44de80(Ctx *ctx, Obj3C *obj)
{
    Obj3C *cur;

    cur = obj->next;
    if (cur == 0) {
        return;
    }

    if (!(ctx->flags & 0x08000000)) {
        if (obj != ctx->owner) {
            return;
        }
    } else {
        Ctx08 *c8;
        c8 = ctx->field00->field08;
        if (c8->field21 != 0) {
            if (obj != ((Obj3C **)c8->field00)[(unsigned int)c8->field21 - 1]) {
                return;
            }
        }
    }

    {
        Obj38 *desc;
        char *entry;
        int i;

        desc = obj->desc;
        i = 0;
        entry = desc->entries;
        if (desc->count > 0) {
            do {
                fn_44dda0(ctx, obj->field18, entry, cur, (unsigned int)cur->word0C);
                i++;
                entry += 8;
            } while (i < (int)obj->desc->count);
        }
    }
}
