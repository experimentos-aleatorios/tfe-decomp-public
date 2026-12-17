/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00485050..0x004853b0 (852 B code / 864 B span), TU 83 (GAME).
 * - Two functions in one contiguous span (libjpeg colorspace default setup):
 *   t_485050 is a frame-less __fastcall dispatcher that maps p->field_24 to
 *   the target colorspace mode and tail-jumps into static worker fn_4850c0;
 *   the worker populates the per-component 0x54-byte Item records at items+0x3c
 *   (RGB/YCbCr/CMYK/YCCK/grayscale/unknown) and reports errors 7 / 0x12 / 0x18
 *   through the diagnostic vtable.
 * - EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 *   (documented expansion of /O2 without /Gy so both functions remain packed
 *   in one contiguous .text section matching PC.EXE).
 */

typedef struct Obj Obj;

typedef struct Vt {
    void (__fastcall *fn0)(Obj *);   /* +0x00 */
    int pad04[4];                    /* +0x04 */
    int field_14;                    /* +0x14 */
    int field_18;                    /* +0x18 */
    int field_1c;                    /* +0x1c */
} Vt;

typedef struct Item {
    int type;      /* +0x00 */
    int field_04;  /* +0x04 */
    int field_08;  /* +0x08 */
    int field_0c;  /* +0x0c */
    int field_10;  /* +0x10 */
    int field_14;  /* +0x14 */
    int field_18;  /* +0x18 */
    int pad[14];   /* +0x1c */
} Item;

struct Obj {
    Vt *vt;           /* +0x00 */
    int pad04[3];     /* +0x04 */
    int field_10;     /* +0x10 */
    int pad14[3];     /* +0x14 */
    int field_20;     /* +0x20 */
    int field_24;     /* +0x24 */
    int pad28[3];     /* +0x28 */
    int field_34;     /* +0x34 */
    int field_38;     /* +0x38 */
    Item *items;      /* +0x3c */
    int pad40[34];    /* +0x40 */
    int field_c8;     /* +0xc8 */
    int padcc[2];     /* +0xcc */
    int field_d4;     /* +0xd4 */
};

static __inline void SetItem(Item *it, int type, int a, int b, int c, int d, int e)
{
    it->type = type;
    it->field_08 = a;
    it->field_0c = b;
    it->field_10 = c;
    it->field_14 = d;
    it->field_18 = e;
}

static void __fastcall fn_4850c0(Obj *p, int mode);

void __fastcall t_485050(Obj *p)
{
    switch (p->field_24) {
    case 1: fn_4850c0(p, 1); return;
    case 2: fn_4850c0(p, 3); return;
    case 3: fn_4850c0(p, 3); return;
    case 4: fn_4850c0(p, 4); return;
    case 5: fn_4850c0(p, 5); return;
    case 0: fn_4850c0(p, 0); return;
    default:
        p->vt->field_14 = 7;
        p->vt->fn0(p);
        return;
    }
}

static void __fastcall fn_4850c0(Obj *p, int mode)
{
    int i;

    if (p->field_10 != 0x64) {
        p->vt->field_14 = 0x12;
        p->vt->field_18 = p->field_10;
        p->vt->fn0(p);
    }

    p->field_38 = mode;
    p->field_c8 = 0;
    p->field_d4 = 0;

    switch (mode) {
    case 1:
        p->field_c8 = 1;
        p->field_34 = 1;
        SetItem(&p->items[0], 1, 1, 1, 0, 0, 0);
        return;
    case 2:
        p->field_d4 = 1;
        p->field_34 = 3;
        SetItem(&p->items[0], 0x52, 1, 1, 0, 0, 0);
        SetItem(&p->items[1], 0x47, 1, 1, 0, 0, 0);
        SetItem(&p->items[2], 0x42, 1, 1, 0, 0, 0);
        return;
    case 3:
        p->field_c8 = 1;
        p->field_34 = 3;
        SetItem(&p->items[0], 1, 2, 2, 0, 0, 0);
        SetItem(&p->items[1], 2, 1, 1, 1, 1, 1);
        SetItem(&p->items[2], 3, 1, 1, 1, 1, 1);
        return;
    case 4:
        p->field_d4 = 1;
        p->field_34 = 4;
        SetItem(&p->items[0], 0x43, 1, 1, 0, 0, 0);
        SetItem(&p->items[1], 0x4d, 1, 1, 0, 0, 0);
        SetItem(&p->items[2], 0x59, 1, 1, 0, 0, 0);
        SetItem(&p->items[3], 0x4b, 1, 1, 0, 0, 0);
        return;
    case 5:
        p->field_d4 = 1;
        p->field_34 = 4;
        SetItem(&p->items[0], 1, 2, 2, 0, 0, 0);
        SetItem(&p->items[1], 2, 1, 1, 1, 1, 1);
        SetItem(&p->items[2], 3, 1, 1, 1, 1, 1);
        SetItem(&p->items[3], 4, 2, 2, 0, 0, 0);
        return;
    case 0:
        p->field_34 = p->field_20;
        if (p->field_34 < 1 || p->field_34 > 10) {
            p->vt->field_14 = 0x18;
            p->vt->field_18 = p->field_34;
            p->vt->field_1c = 10;
            p->vt->fn0(p);
        }
        for (i = 0; i < p->field_34; i++)
            SetItem(&p->items[i], i, 1, 1, 0, 0, 0);
        return;
    default:
        p->vt->field_14 = 8;
        p->vt->fn0(p);
        return;
    }
}
