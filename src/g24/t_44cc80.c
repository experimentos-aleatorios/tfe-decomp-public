/*
 * probes/r_44cc80/READABLE.c -- Clean C reconstruction of 0x0044cc80 (204 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044cc80..0x0044cd4c (TU 24, 204 B code / 208 B span).
 * - Semantics: Resolves an entity's associated object through two index tables
 *   (g_00a690a0 indexed by entity->f02, then g_00a312e4). If found, initializes
 *   object tint to 0x808080, copies negated X / Y / Z from entity fields into
 *   object sub-struct offsets 0x10/0x12/0x14, copies owner rotation words
 *   (0x318/0x31a/0x31c) into sub-struct 0x40/0x42/0x44, calls fn_447ea0 to
 *   compute/store owner->f31e, then calls fn_44e840 and fn_447450.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (208/204, differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct ObjSub {
    char pad0[0x10];
    short f10;
    short f12;
    short f14;
    char pad16[0x2A];
    short f40;
    short f42;
    short f44;
} ObjSub;

typedef struct Obj {
    char pad0[4];
    ObjSub *sub;
    char pad8[0x18];
    unsigned int f20;
} Obj;

typedef struct Owner {
    char pad0[0x318];
    short f318;
    short f31a;
    short f31c;
    short f31e;
    char f320[1]; /* address taken */
} Owner;

typedef struct Entity {
    short f00;
    short f02;
    Owner *owner;
    short f08;
    short pad0a;
    short f0c;
    short pad0e;
    short f10;
} Entity;

extern unsigned short g_00a690a0[];
extern Obj *g_00a312e4[];
extern int g_00a2d7d4;
extern char g_00a5c680[];

extern short __fastcall fn_447ea0(Obj *obj, short *a, char *b, int c);
extern void __fastcall fn_44e840(ObjSub *sub, char *p);
extern void __fastcall fn_447450(Obj *obj, ObjSub *sub, int a, int b, int c);

void __fastcall t_44cc80(Entity *self)
{
    Obj *obj;
    unsigned short idx;

    idx = g_00a690a0[self->f02];
    obj = g_00a312e4[idx];
    if (obj == 0) {
        return;
    }

    obj->f20 = 0x808080;

    obj->sub->f10 = -self->f08;
    obj->sub->f12 = self->f0c;
    obj->sub->f14 = self->f10;

    obj->sub->f40 = self->owner->f318;
    obj->sub->f42 = self->owner->f31a;
    obj->sub->f44 = self->owner->f31c;

    self->owner->f31e = fn_447ea0(obj, &self->owner->f318, self->owner->f320, self->owner->f31e);
    fn_44e840(obj->sub, g_00a5c680);
    fn_447450(obj, obj->sub, g_00a2d7d4, 1, 2);
}
