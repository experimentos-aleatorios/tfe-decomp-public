/* cand */
typedef struct Rect {
    int left;
    int top;
    int right;
    int bottom;
    int unused;
} Rect;

typedef struct Obj {
    char pad0[8];
    void *field8;
} Obj;

typedef struct Tile {
    unsigned char data[0x84];
} Tile;

typedef struct Container {
    Tile tiles[300];
    int count;
} Container;

extern int *g_005ea754;
extern int g_005e8edc;
extern Container *g_005db368[];

typedef struct RectRef { Rect *rect; } RectRef;
extern void __fastcall fn_45f540(void *entry, RectRef ref);

int __fastcall t_45f7b0(Obj *obj, int idx, int left, int top, int width, int height)
{
    int mode;
    int offset;

    mode = *g_005ea754;
    if (mode == 1)
        return 0;
    if (mode == 2 && g_005e8edc == 1)
        return 0;

    offset = 0;
    if (obj->field8 != 0) {
        Rect rect;
        Container *c;
        int i, count;

        rect.left = left;
        rect.top = top;
        rect.right = left + width;
        rect.bottom = top + height;
        rect.unused = 0;

        c = g_005db368[idx];
        count = c->count;
        i = 0;
        if (count > offset) {
            do {
                RectRef ref;
                ref.rect = &rect;
                fn_45f540(&c->tiles[i], ref);
                c = g_005db368[idx];
                i++;
            } while (i < c->count);
        }
    } else {
        obj->field8 = g_005db368[idx];
    }
    return 1;
}
