/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040fc40 (TU 0, GAME).
 * - Semantics: Hands a list's info block to fn_40d0d0, then assigns palette-like
 *   XYZ shorts to each non-null list element.  The first element uses the
 *   object's XYZ plus the base deltas; later elements use successive delta
 *   entries.  The element count is reloaded from the info block each pass,
 *   matching the original's conservative aliasing behavior.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 160/160 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Info {
    unsigned char reserved[4];
    unsigned char count;
} Info;

typedef struct List {
    void **items;
    Info *info;
} List;

typedef struct Node {
    void *a;
    void *b;
    List *list;
} Node;

typedef struct Obj {
    Node *node;
    unsigned char reserved[0x10];
    short x;
    short y;
    short z;
} Obj;

typedef struct Elem {
    unsigned char reserved[0x40];
    short x;
    short y;
    short z;
} Elem;

extern short g_00a69160[];
extern void __fastcall fn_40d0d0(Info *info);

void __fastcall t_40fc40(Obj *obj)
{
    List *list;
    unsigned char count;
    int i;
    int step;

    list = obj->node->list;
    fn_40d0d0(list->info);

    if (list->items == 0)
        return;

    step = 0;
    i = 0;
    count = list->info->count;

    while (i < count) {
        Elem *elem = (Elem *)list->items[i];
        if (elem != 0) {
            if (step != 0) {
                elem->x = g_00a69160[step];
                elem->y = g_00a69160[step + 1];
                elem->z = g_00a69160[step + 2];
            } else {
                elem->x = (short)(obj->x + g_00a69160[0]);
                elem->y = (short)(obj->y + g_00a69160[1]);
                elem->z = (short)(obj->z + g_00a69160[2]);
            }
        }
        i++;
        step += 3;
        count = list->info->count;
    }
}
