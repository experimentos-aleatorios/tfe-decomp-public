/* PORT NOTES:
 * Target: PC.EXE VA 0x0042f870..0x0042f9db (363 B code, 368 B span)
 * TU 14, GAME. __fastcall, MSVC 5.0 SP3 /O2 /Gr.
 * Semantics: entity state dispatch - checks f304 type, handles flag clears,
 * type 0x10->0x11 transition, type 0x12 movement/finalize, type 0x11/0x13 idle.
 * Verified: 368/368 B, 0 differing, lawcheck CLEAN.
 */

extern unsigned char g_00a366d8;

typedef struct Entity {
    unsigned char pad000[0x200];
    int f200;                  /* 0x200 */
    unsigned char pad204[0x4];
    int f208;                  /* 0x208 */
    unsigned char pad20c[0xc];
    short f218;                /* 0x218 */
    unsigned char pad21a[0x2];
    short f21c;                /* 0x21c */
    unsigned char pad21e[0x2a];
    unsigned int flags;        /* 0x248 */
    unsigned char pad24c[0x48];
    unsigned int f294;         /* 0x294 */
    unsigned char pad298[0x20];
    short f2b8;                /* 0x2b8 */
    unsigned char pad2ba[0x30];
    unsigned char f2ea;        /* 0x2ea */
    unsigned char f2eb;        /* 0x2eb */
    unsigned char pad2ec[0x1];
    unsigned char f2ed;        /* 0x2ed */
    unsigned char pad2ee[0x16];
    unsigned char f304;        /* 0x304 */
    unsigned char pad305[0xa];
    unsigned char f30f;        /* 0x30f */
} Entity;

extern void __fastcall fn_4353c0(void);
extern void __fastcall fn_42f720(Entity *o, unsigned int x);
extern int __fastcall fn_4412f0(Entity *o, int sx, int sy, int *out);
extern void __fastcall fn_40f9a0(Entity *o, int *v);
extern void __fastcall fn_410d20(Entity *o);

int __fastcall t_42f870(Entity *o)
{
    int out[4];
    unsigned char t;
    int ret;

    ret = 0;
    t = o->f304;
    if (t == 0x35 || t == 0x34 || t == 0x37 || t == 0x10 || t == 0x12 ||
        t == 0x11 || t == 0x13) {
        if (o->flags & 1) {
            fn_4353c0();
            g_00a366d8 = 0;
        }
        ret = 1;
    }

    t = o->f304;
    if (t == 0x10 && (o->f294 & t)) {
        fn_42f720(o, 0x11);
        return 1;
    }
    if (t == 0x12 && !(o->flags & 1) && (o->flags & 0x180000) &&
        (o->f294 & 0x10)) {
        o->f2ea = (unsigned char)(o->f200 >> 17);
        o->f2eb = (unsigned char)(o->f208 >> 17);
        o->flags = (o->flags & ~0x800) | 0x2000000;
        o->f2b8 = 0;
        o->f2ed = 0;
        o->f30f = 0;
        o->f21c = 0;
        o->f218 = 0;
        if (fn_4412f0(o, o->f200 >> 8, o->f208 >> 8, out)) {
            fn_40f9a0(o, out);
        }
        fn_410d20(o);
        return 1;
    }
    if (t == 0x11 || t == 0x13) {
        if (o->f294 & 0x10) {
            o->f294 &= ~0x18;
            o->f2ed = 5;
            return 0;
        }
        return 1;
    }

    return ret;
}
