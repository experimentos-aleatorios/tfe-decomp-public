#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
PORT NOTES:
PC.EXE 0x00433510 (611 B code / 624 B span), TU 16, MSVC 5.0 SP3 /nologo /Gr /O2 /c.
 Baseline check.
 Peer branch.
 Later check.
 Peer87.
*/
typedef struct Obj433510 {
    unsigned char flags;
    unsigned char pad1;
    short field_02;
    short rel_x;
    short pad06;
    short field_08;
    short pad0a;
    int pos_x;
    int pos_y;
    int field_14;
    short pad18;
    short field_1a;
    short field_1c;
    short pos_y16;
    short field_20;
    short field_22;
} Obj433510;

typedef struct Coord { short x; short y; short z; } Coord;
typedef struct MoveResult { short x; short y; short z; short w; } MoveResult;
typedef struct Obj4334d0 { unsigned char pad0[0x0c]; int pos_x; unsigned char pad10[0x04]; int pos_y; } Obj4334d0;

extern int __fastcall fn_4412f0(int zero, int x, int y, short *out);
extern void __fastcall fn_433450(Obj433510 *o, int a, int b);
extern void __fastcall fn_4334d0(Obj4334d0 *o, int param);
extern int __fastcall fn_41d200(int zero, Coord *coord, MoveResult *out, int count, int step, int limit);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern short g_00a37c72;

void __fastcall t_433510(Obj433510 *o)
{
    struct {
        MoveResult mv;
        Coord coord;
        short pad;
        short out[8];
    } s;
    short saved;
    unsigned int flags;

    s.coord.x = (short)(o->pos_x >> 8);
    s.coord.z = (short)(o->field_14 >> 8);
    s.coord.y = (short)((o->pos_y >> 8) + 16);

    if (fn_4412f0(0, s.coord.x, s.coord.z, s.out)) {
        int py;
        short py16;
        int dy;
        int hi1;
        int hi2;
        int lo1;
        int lo2;
        int pyshift;
        o->field_02 = s.out[2];
        py = o->pos_y;
        pyshift = py >> 8;
        py16 = o->pos_y16;
        saved = py16;
        dy = py - py16;
        lo1 = 16 - pyshift;
        hi1 = 16 - (dy >> 8);
        lo2 = -16 - pyshift;
        hi2 = -16 - (dy >> 8);
        flags = *(unsigned int *)s.out;

        if ((flags & 0x2000) && hi1 >= s.out[3] && lo1 <= s.out[3]) {
            o->pos_y16 = (short)-saved;
            goto common;
        }

        if ((flags & 0x1000) && lo2 >= s.out[5] && hi2 <= s.out[5]) {
            if (flags & 0x10000000) {
                o->flags |= 0x60;
                if (!(flags & 0x08000000))
                    goto done;
                fn_4334d0((Obj4334d0 *)o, lo2);
                return;
            }
            fn_433450(o, lo2, s.out[5]);
            flags = *(unsigned int *)s.out;
        }

        if ((flags & 0x4000) && lo2 >= s.out[4] && hi2 <= s.out[4]) {
            if (flags & 0x80000000) {
                o->flags |= 0x60;
                if (!(flags & 0x40000000))
                    goto done;
                fn_4334d0((Obj4334d0 *)o, lo2);
                return;
            }
            fn_433450(o, lo2, s.out[4]);
            flags = *(unsigned int *)s.out;
        }

        if (!(flags & 0x5000))
            o->flags |= 0x40;
        goto common;
    }

    o->flags |= 0x60;

common:
    if (o->flags & 0x20)
        return;

    if (o->flags & 0x80) {
        short v = o->pos_y16;
        o->pos_y -= (int)v;
        o->pos_y16 = (short)(v - 1000);
        return;
    }

    {
        short cy = o->pos_y16;
        int a = abs((int)cy);
        s.mv.y = cy;
        s.mv.x = (short)(o->field_1c >> 8);
        o->rel_x = (short)(o->rel_x + a);
        o->field_08 = (short)(o->field_08 + a);
        s.mv.z = (short)(o->field_20 >> 8);

        if (fn_41d200(0, &s.coord, &s.mv, 50, 0x28000, 0x640)) {
            unsigned char f = o->flags;
            int n = (f & 0x0f) + 1;
            n &= 0x0f;
            o->flags = (unsigned char)((f & 0xf0) | (unsigned char)n);
            if (n)
                fn_42e740(g_00a37c72, 0x2666 / n, 2, 0);
            o->field_1c = (short)((unsigned char)s.mv.x << 8);
            o->field_20 = (short)((unsigned char)s.mv.z << 8);
            if (s.mv.x != 0 || s.mv.z != 0)
                return;
            o->flags |= 0x80;
            return;
        }

        {
            int dx = o->field_1c;
            short cy2;
            o->pos_x -= dx;
            cy2 = o->pos_y16;
            o->pos_y -= cy2;
            o->field_14 -= (int)o->field_20;
            o->pos_y16 = (short)(cy2 - 1000);
        }
    }

done:
    return;
}
