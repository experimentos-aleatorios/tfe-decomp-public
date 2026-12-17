/* PORT NOTES:
 * - Two real functions share the span.
 * - EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */
#include <string.h>
#pragma intrinsic(memcpy)

typedef struct ModelBlock {
    unsigned int dw[442];
} ModelBlock;

typedef struct Rec {
    int self;
    int flags;
    int pad08[17];
    int extra;
    int pad50;
    int slot0;
    int slot1;
    int slot2;
    int slot3;
    int state;
    int field68;
} Rec;

typedef struct Out {
    int pad000[379];
    int mask;
    int pad5F0[47];
    int pick1;
    int pick2;
    int pick0;
    int pick3;
    int pick3flag;
} Out;

#define RANK_NONE 0xFFFF

extern ModelBlock g_005ea080[];
extern int g_005f1608;
extern int g_005f160c;
extern int g_004b75b4;
extern int g_004b75dc;
extern int g_004b7810;
extern int g_004b7814;
extern int g_004b7818;
extern int g_004b781c;

extern int __fastcall fn_464fa0(void);
extern int __fastcall fn_464700(int handle, int cls);
extern int __fastcall fn_464680(int key0, int key1, int key2, int key3, int key4, int flags);

int __fastcall t_464fd0(ModelBlock *dst)
{
    if (g_005f1608) {
        g_004b75b4 = 1;
        g_004b75dc = 0;
    }

    if (fn_464fa0()) {
        int entry = g_005f160c;
        if (entry > 0) {
            memcpy(dst, &g_005ea080[entry], sizeof(ModelBlock));
            return 1;
        }
    }
    return 0;
}

int __stdcall t_465030(Rec *rec, Out *out)
{
    int handle;

    if (rec == 0)
        return 0;

    {
        int empty;
        empty = (rec->flags == 0);
        if (empty & 0x1000)
            return 1;
    }

    handle = fn_464680(rec->slot0, rec->slot1, rec->slot2, rec->slot3, rec->state, rec->extra);

    if (rec->slot1 == 0 && rec->slot2 == 0 && rec->slot3 == 0) {
        if (g_004b781c == RANK_NONE) {
            g_004b781c = fn_464700(handle, 3);
            out->pick3 = handle;
            out->pick3flag = 1;
            if (rec->flags & 1) {
                if (rec->field68 & 0x100)
                    out->pick3flag = 0;
            }
        } else {
            int r = fn_464700(handle, 3);
            if (r < g_004b781c) {
                g_004b781c = r;
                out->pick3 = handle;
                out->pick3flag = 1;
                if (rec->flags & 1) {
                    if (rec->field68 & 0x100)
                        out->pick3flag = 0;
                }
            } else {
                goto done;
            }
        }
    } else {
        int r;
        if (g_004b7810 == RANK_NONE) {
            g_004b7810 = fn_464700(handle, 0);
            out->pick0 = handle;
        } else {
            r = fn_464700(handle, 0);
            if (r < g_004b7810) {
                g_004b7810 = r;
                out->pick0 = handle;
            }
        }
        if (g_004b7814 == RANK_NONE) {
            g_004b7814 = fn_464700(handle, 1);
            out->pick1 = handle;
        } else {
            r = fn_464700(handle, 1);
            if (r < g_004b7814) {
                g_004b7814 = r;
                out->pick1 = handle;
            }
        }
        if (g_004b7818 == RANK_NONE) {
            g_004b7818 = fn_464700(handle, 2);
            out->pick2 = handle;
        } else {
            r = fn_464700(handle, 2);
            if (r < g_004b7818) {
                g_004b7818 = r;
                out->pick2 = handle;
            }
        }
    }

done:
    out->mask |= handle;
    return 1;
}
