#include <windows.h>
/*
 * PORT NOTES:
 * - PC.EXE @ 0x00451480 (512 B code / 512 B span, TU 26, __fastcall).
 * - Per-frame update over 64 entities, scanned backward by 0x48-byte stride.
 * - base tracks the entity start (cls at +0, flags at +2); the loop cursor
 *   is rebased by the compiler to the flags word at base+2.
 */
#include <stdlib.h>

typedef struct Pkt {
    unsigned char pad[0x40];
    short s40;
    short s42;
    short s44;
} Pkt;

typedef struct Obj2 {
    void *pad0;
    Pkt  *pkt;
} Obj2;

typedef struct Obj1 {
    void *pad0;
    Obj2 *o2;
} Obj1;

typedef union Scale {
    short s[4];
    int   i[2];
} Scale;

typedef struct Base {
    short   cls;
    short   flags;      /* base+2 */
    unsigned char pad04[0x0c];
    Obj1   *p0e;        /* base+0x10 */
    short   x;          /* base+0x14 */
    short   y;          /* base+0x16 */
    short   z;          /* base+0x18 */
    short   pad1a;      /* base+0x1a */
    short   rotA;       /* base+0x1c */
    short   rotB;       /* base+0x1e */
    short   rotC;       /* base+0x20 */
    unsigned char pad22[0x04];
    short   f24;        /* base+0x26 */
    unsigned char pad28[0x04];
    Scale   sc;         /* base+0x2c */
    short   frame;      /* base+0x34 */
    unsigned char pad36[0x0e];
    int     f42;        /* base+0x44 */
} Base;

typedef struct SysCtx {
    unsigned char pad[0x248];
    int  state;
} SysCtx;

extern Base   g_00a2d338;
extern SysCtx *g_004c6560;
extern int    g_00a2f0c0;
extern int    g_00a2f0c4;
extern int    g_00a2d7ec;
extern short  g_00a5c660;
extern short  g_00a5c664;
extern short  g_00a5c66a;

extern void __fastcall fn_451270(Base *b);
extern void __fastcall fn_4513a0(Base *b);
extern void __fastcall fn_4508a0(Base *b);
extern void __fastcall fn_4385a0(Base *b, int dx, int dy);
extern int  __fastcall fn_450b20(Base *b);
extern void __fastcall fn_418ae0(void *obj, int a, int b);
extern void __fastcall fn_425720(Base *b, int d, int e, int f);

void __fastcall t_451480(void)
{
    Base *base;
    int i;

    base = &g_00a2d338;
    for (i = 0x40; i != 0; i--) {
        int dx;
        int dy;
        int t;
        short cls;

        if (base->flags == 0) goto next;
        if (g_004c6560->state & 0x780000) {
            base->flags = 0;
            goto next;
        }
        if (base->flags & 2) {
            fn_451270(base);
            fn_4513a0(base);
        }
        if (base->flags & 0x40) {
            fn_4508a0(base);
        }
        if (base->flags == 0) goto next;

        dx = -(base->x / 512);
        dy = base->z / 512;

        cls = base->cls;
        if (cls == 7 || cls == 3) {
            fn_4385a0(base, dx, dy);
        }

        if (base->flags & 4) {
            base->rotA = 0;
            base->rotB = (short)(0x400 - g_00a5c66a);
            base->rotC = 0xC00;
        } else if (!(base->flags & 0x100)) {
            base->rotA = 0x400;
            base->rotB = 0x400;
            base->rotC = 0x800;
        }

        cls = base->cls;
        if (cls == 8) {
            if (base->f24 > 4) {
                base->rotB = (short)(base->rotB + (short)0xFF00);
            }
            t = fn_450b20(base);
            if (t != 0) {
                fn_418ae0((void *)((t << 16) + 0x100),
                          ((int)base->y << 16) + 0x100,
                          ((int)base->x << 16) + (int)base->z);
            }
        }

        cls = base->cls;
        if (cls == 9) {
            base->rotB = (short)(base->rotB + (short)0xFF00);
        }

        cls = base->cls;
        if (cls == 0) {
            Pkt *pk;
            short frame;
            pk = base->p0e->o2->pkt;
            if (pk != 0) {
                frame = base->frame;
                pk->s40 = frame;
                pk->s44 = 0;
                pk->s42 = 0;
                base->frame = (short)(base->frame + 0x200);
            }
        }

        t = g_00a2f0c0 - dx;
        if (abs(t) > 5) goto next;
        t = g_00a2f0c4 - dy;
        if (abs(t) > 5) goto next;

        {
            int vx;
            int vz;
            int dist2;

            vx = (int)g_00a5c660 + (int)base->x;
            vz = (int)g_00a5c664 + (int)base->z;
            dist2 = vx * vx + vz * vz;
            if (dist2 > 0x790000) goto next;
        }

        {
            Scale save;
            save = base->sc;
            base->sc.s[2] = 0x100;
            base->sc.s[1] = 0x100;
            base->sc.s[0] = 0x100;
            fn_425720(base, g_00a2d7ec, base->f42, 0);
            base->sc = save;
        }

    next:
        base--;
    }
}
