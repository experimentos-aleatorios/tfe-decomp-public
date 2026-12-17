#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * cand.c v2 - 42fb40 loop analysis
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Event {
    u8 pad0[0x30];
    u8 type;            /* +0x30 */
    u8 pad31[0x15];
    u8 byte46;          /* +0x46 */
} Event;

typedef struct TableEntry {
    short type;         /* +0x00 */
    u8 pad2[6];
    void *owner;        /* +0x08 */
    u8 padC[0x3c];
} TableEntry;

typedef struct Entity {
    u8 pad0[0xf0];
    u8 padF0[0x158];
    u32 flags248;       /* +0x248 */
    u8 pad24c[0xa1];
    u8 byte2ed;         /* +0x2ed */
    u8 pad2ee[0xc];
    u8 byte2fa;         /* +0x2fa */
} Entity;

typedef struct {
    unsigned char b0 : 8;
    unsigned char b1 : 8;
} FlagWord;

typedef struct Ret46 {
    u8 pad0[0x46];
    u8 byte46;
} Ret46;

extern int __fastcall fn_418dd0(void);
extern void __fastcall fn_42e740(int a, int b, int c, int d);
extern void __fastcall fn_430580(Entity *a);
extern void __fastcall fn_430790(Entity *ecx, int edx, Event *a, int b, void *c);
extern Ret46 *__fastcall fn_433a50(Entity *obj, u8 val, int lo, int hi);
extern void __fastcall fn_424b60(Entity *obj, int a, int b, int c);

extern int g_00a366a8;
extern TableEntry *g_00a366ac;
extern short g_00a37c50[];

int __fastcall t_42fb40(Entity *self, Event *evt, Event *arg3)
{
    TableEntry *p;
    Event *e;
    Entity *s;
    Ret46 *r;

    p = g_00a366ac;
    e = evt;
    s = self;

    if (e->type == 0x81) {
        if (s->flags248 & 1) {
            fn_430580(s);
            s->byte2ed = 0x14;
        } else {
            fn_42e740((int)g_00a37c50[fn_418dd0() & 3], 0x2666, 0, (int)s);
            s->byte2ed = 0x28;
        }

        fn_430790(s, 0, e, 0x25, (u8 *)e + 0xc);

        {
            int i;
            int count;

            count = g_00a366a8;
            i = 0;
            if (count > 0) {
                do {
                    if (p->type == 0x20 && p->owner == (void *)s) {
                        p->type = 0;
                    }
                    count = g_00a366a8;
                    i++;
                    p++;
                } while (i < count);
            }
        }

        {
            short *w;
            int j;

            w = (short *)((unsigned char *)s + 0xf0);
            j = 0x30;
            do {
                *w &= ~0x40;
                w++;
            } while (--j);
        }

        {
            u8 v = arg3->byte46;
            v--;
            s->byte2fa = v;
            r = fn_433a50(s, v, 0x40, 0x1f40);
        }

        if (r != 0) {
            if (r->byte46 != 1) {
                fn_424b60(s, 0x20, 0x808080, (u32)r->byte46 - 1);
            }
        }

        return 1;
    }

    return 0;
}
