/*
 * PORT NOTES:
 * - Target: PC.EXE @ 0x0042ffa0 (435 B code / 448 B span, GAME TU 14)
 * - Calling convention: __fastcall (self in ECX, slot in EDX; arg2, arg3 on stack)
 * - Looks up obj from g_00a3669c[slot], ev from g_00a366a4[slot], clears bits
 *   0x3C0 in self->flags_248. Dispatches through fn_42fe90/fcd0/fb40/f9e0/fac0/fa60/fc40
 *   chain; on 0x200000 flag (and not bit0 of flags_24) performs state 0x14 path with
 *   fn_430580/40dd90/430790, otherwise plays sound via fn_42e740 and fn_430790.
 * - Null-obj path: fn_42fe90 then fn_40dd90 + fn_430790(self,0,0,0x20,0).
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct Self {
    unsigned char pad0[0x248];
    unsigned int flags_248;
    unsigned char pad24c[0xa1];
    unsigned char state_2ed;
    unsigned char pad2ee[0x4];
    unsigned char field_2f2;
    unsigned char pad2f3[0x11];
    unsigned char field_304;
} Self;

typedef struct Obj {
    unsigned char pad0[0xc];
    unsigned char pos_c[1];
    unsigned char pad0d[0x17];
    unsigned char flags_24;
    unsigned char pad25[3];
    unsigned int flags_28;
    unsigned char pad2c[4];
    unsigned char kind_30;
} Obj;

typedef struct Ev {
    char pad0[0x40];
} Ev;

typedef struct Arg2 {
    char pad0[0x40];
} Arg2;

extern Obj **g_00a3669c;
extern Ev **g_00a366a4;
extern short g_00a37c50[];
extern short g_00a37c58;

extern int __fastcall fn_418dd0(void);
extern void __fastcall fn_40dd90(Self *self, int unused);
extern int __fastcall fn_42fe90(Ev *ev, Self *self, Arg2 *arg2);
extern int __fastcall fn_42fb40(Self *self, Obj *obj, Arg2 *arg2);
extern int __fastcall fn_42fc40(Self *self, Obj *obj, Arg2 *arg2);
extern int __fastcall fn_42fcd0(Self *self, Obj *obj);
extern int __fastcall fn_42f9e0(Self *self, Obj *obj, Arg2 *arg2);
extern int __fastcall fn_42fa60(Self *self, Obj *obj, Arg2 *arg2);
extern int __fastcall fn_42fac0(Self *self, Obj *obj, Arg2 *arg2);
extern void __fastcall fn_42e740(int v, int a, int unused, Self *self);
extern void __fastcall fn_430580(Self *self);
extern void __fastcall fn_430790(Self *self, int a, int b, int c, void *p);

void __fastcall t_42ffa0(Self *self, int slot, Arg2 *arg2, Arg2 *arg3)
{
    Obj *obj;
    Ev *ev;
    int v;

    ev = g_00a366a4[slot];
    obj = g_00a3669c[slot];
    self->flags_248 &= 0xfffffc3f;

    if (obj != 0) {
        if (self->state_2ed != 0)
            return;
        if (self->field_304 == 0x35)
            return;
        if (self->field_304 == 0x37)
            return;
        if (fn_42fe90(ev, self, arg3) != 0)
            return;
        if (fn_42fcd0(self, obj) != 0)
            return;
        if (fn_42fb40(self, obj, arg3) != 0)
            return;
        if (fn_42f9e0(self, obj, arg3) != 0)
            return;
        if (fn_42fac0(self, obj, arg3) != 0)
            return;
        if (fn_42fa60(self, obj, arg3) != 0)
            return;
        if (fn_42fc40(self, obj, arg3) != 0)
            return;

        if ((obj->flags_28 & 0x200000) != 0 && (obj->flags_24 & 1) == 0) {
            obj->flags_28 &= 0xf7ffffff;
            self->state_2ed = 0x14;
            fn_430580(self);
            fn_40dd90(self, 0);
            fn_430790(self, 0, 0, (obj->kind_30 != 0x87) ? 0x20 : 0x26, &obj->pos_c);
            return;
        }

        if (self->field_2f2 == 0x11) {
            fn_42e740(g_00a37c58, 0x2666, 0, self);
        } else {
            fn_42e740(g_00a37c50[fn_418dd0() & 3], 0x2666, 0, self);
        }
        fn_40dd90(self, 0);
        fn_430790(self, 0, 0, 0x21, &obj->pos_c);
        return;
    }

    if (fn_42fe90(ev, self, arg3) != 0)
        return;
    fn_40dd90(self, 0);
    fn_430790(self, 0, 0, 0x20, 0);
}