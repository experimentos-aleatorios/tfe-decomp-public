/* PORT NOTES */
#include <stddef.h>

typedef struct Entity {
    unsigned char pad000[0x200];
    int f200;
    unsigned char pad204[0x4];
    int f208;
    unsigned char pad20c[0xc];
    short f218;
    unsigned char pad21a[0x2];
    short f21c;
    unsigned char pad21e[0x2a];
    unsigned int flags;
    unsigned int flags4c;
    unsigned char pad250[0x44];
    unsigned int f294;
    unsigned char pad298[0x4];
    short f29c;
    short f29e;
    unsigned char pad2a0[0x1c];
    short f2bc;
    unsigned char pad2be[0x18];
    short f2d6;
    short f2d8;
    unsigned char pad2da[0x12];
    unsigned char f2ec;
    unsigned char pad2ed[0x4];
    unsigned char f2f1;
} Entity;

typedef struct ModeEntry {
    unsigned long m0;
    unsigned long m4;
    unsigned char pad8[28];
} ModeEntry;

typedef struct QueryResult {
    unsigned char data[16];
} QueryResult;

extern ModeEntry *g_00a2fa00;

extern int __fastcall fn_4412f0(Entity *o, int a2, int a3, QueryResult *out);
extern void __fastcall fn_40f9a0(Entity *o, QueryResult *out);
extern void __fastcall fn_43b0f0(unsigned short id, QueryResult *out);
extern void __fastcall fn_40ed40(Entity *o, int handle);
extern void __fastcall fn_40f100(Entity *o);
extern short __fastcall fn_40cff0(int a1);
extern short __fastcall fn_40d010(int a1);
extern void __fastcall fn_40cc30(Entity *o, short idx);
extern void __fastcall fn_4456a0(Entity *o, int a2, int a3, QueryResult *out);

void __fastcall t_410940(Entity *o, int handle)
{
    QueryResult rec;
    unsigned long flags;
    int term;
    signed char delta;

    if (handle == -1)
        return;

    if (fn_4412f0(o, o->f29c, o->f29e, &rec)) {
        flags = o->flags;
        if (!(flags & 0x400u) && !o->f2f1 && !o->f2ec &&
            !(o->f294 & 0x1800u) && !(flags & 0x20u))
            fn_40f9a0(o, &rec);
    } else {
        fn_43b0f0(o->f2bc, &rec);
        o->f21c = 0;
        o->f218 = 0;
    }

    if (!o->f2ec) {
        fn_40ed40(o, handle);
        fn_40f100(o);
        if (o->flags4c & 0x4000u) {
            delta = (signed char)((fn_40cff0(o->f2d6) * o->f2d8) >> 14);
            term = (fn_40d010(o->f2d6) * o->f2d8) >> 14;
            if (o->f2d8)
                o->f2d8 = (short)(o->f2d8 * 60 / 100);
            else
                o->flags4c &= ~0x4000u;
            o->f218 = (short)(o->f218 + (term << 8));
            o->f21c = (short)(o->f21c - (delta << 8));
        }
    }

    fn_40cc30(o, o->f2bc);
    if (o->flags & 0x400u)
        fn_43b0f0(o->f2bc, &rec);

    fn_4456a0(o, 0, 0, &rec);

    {
        unsigned int f = o->flags;
        if (!(f & 0x10000u)) {
            if ((g_00a2fa00[o->f2bc].m4 & 0xc00000u) == 0x400000u)
                goto check_tail2;
        }
        if (!(f & 0x10000u))
            return;
        if ((g_00a2fa00[o->f2bc].m4 & 0xc00000u) != 0x800000u)
            return;
    check_tail2:
        if ((o->f294 & 0x1800u) || (f & 0x20u))
            return;
        o->flags = f | 0x800u;
    }
}
