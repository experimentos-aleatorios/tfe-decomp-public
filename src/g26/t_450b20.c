/* PORT NOTES:
 * Target: PC.EXE VA 0x00450b20 (TU 26, GAME), 1268 B code / 1280 B span.
 * Per-tick object update.  Frame is exactly 0x1c bytes of locals:
 *   [esp+0x10] scalar slot (self pointer, later a probe flag),
 *   [esp+0x14] byte slot (direction, later a scene pointer),
 *   [esp+0x18] scalar slot (probe flag, later loop counter),
 *   [esp+0x1c] 16-byte probe buffer filled by fn_4412f0.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#pragma intrinsic(abs)

typedef struct Probe450b20 {
    int flags;      /* +0x00 */
    short w4;       /* +0x04 */
    short w6;       /* +0x06 */
    short w8;       /* +0x08 */
    short wA;       /* +0x0a */
    int padC;       /* +0x0c */
} Probe450b20;

typedef struct Entry445950 {
    unsigned char pad0[0x62];
    short adjust_x;         /* +0x62 */
    unsigned char pad64[2];
    short adjust_y;         /* +0x66 */
    unsigned char pad68[0x10];
    short id;               /* +0x78 */
    short flags;            /* +0x7a */
} Entry445950;

typedef struct Obj450b20 {
    short s0;               /* +0x00 */
    short s2;               /* +0x02 */
    unsigned char pad04[0x10];
    short x;                /* +0x14 */
    short y;                /* +0x16 */
    short z;                /* +0x18 */
    unsigned char pad1a[0x12];
    short px;               /* +0x2c */
    short py;               /* +0x2e */
    short pz;               /* +0x30 */
    unsigned char pad32[0x0e];
    int field40;            /* +0x40 */
    int field44;            /* +0x44 */
} Obj450b20;

typedef struct Obj312e4 {
    unsigned char pad0[0x0c];
    short field0c;          /* +0x0c */
    short field0e;          /* +0x0e */
    short field10;          /* +0x10 */
    unsigned char pad12[0x12];
    unsigned int flags24;   /* +0x24 */
} Obj312e4;

typedef struct Sub20 {
    unsigned char pad0[0x44];
    short field44;          /* +0x44 */
} Sub20;

typedef struct Obj44bc20 {
    unsigned char pad0[0x20];
    Sub20 *sub20;           /* +0x20 */
    unsigned char pad24[0x1dc];
    int field200;           /* +0x200 */
    int field204;           /* +0x204 */
    int field208;           /* +0x208 */
    unsigned char pad20c[0xe6];
    unsigned char id2f2;    /* +0x2f2 */
} Obj44bc20;

typedef struct Obj6560 {
    unsigned char pad0[0x200];
    int field200;           /* +0x200 */
    int field204;           /* +0x204 */
    int field208;           /* +0x208 */
} Obj6560;

extern int g_004c651c;
extern Obj6560 *g_004c6560;
extern Obj44bc20 *g_00a2d660[];
extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;
extern Entry445950 g_00a2fbdc[];
extern Obj312e4 *g_00a312e4[432];
extern short g_00a37c40;
extern short g_00a37c6c;

extern int __fastcall fn_40cb80(unsigned int flags, int flag);
extern int __fastcall fn_4412f0(void *obj, int x, int y, void *p);
extern int __fastcall fn_41ae90(int dx, int dy);
extern void __fastcall fn_424b60(void *obj, int type, int a, int b);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern void __fastcall fn_42f560(void *self, int v, unsigned int mask);
extern void __fastcall fn_430790(void *obj, int a, int b, int c, void *d);
extern int __fastcall fn_441530(int ecx);
extern char __fastcall fn_450ae0(void *obj);
extern void __fastcall fn_415290(void *obj, int v);

int __fastcall t_450b20(Obj450b20 *self)
{
    unsigned char dir;
    Probe450b20 probe;
    int dx, dy, dz, dist;

    dir = 0;
    if (--self->field40 > 0) {
        short cx;
        short ax;
        Entry445950 *ent;
        int i;
        int neg16;
        int d4000;
        int d1000;

        cx = self->x;
        if (self->px == cx) {
            ax = self->py;
            if (ax == self->y) {
                ax = self->z;
                if (self->pz == ax) {
                    if (fn_4412f0(0, -(int)cx, (int)ax, &probe) != 0) {
                        ent = g_00a2fbdc;
                        for (i = 0; i < 32; i++, ent++) {
                            if ((ent->flags & 1) != 0
                                && (ent->flags & 0x400) == 0
                                && probe.w4 == ent->id)
                                break;
                        }
                        neg16 = -(int)self->y;
                        d1000 = 10000;
                        d4000 = 10000;
                        if ((probe.flags & 0x4000) != 0)
                            d4000 = abs((int)probe.w8 - neg16);
                        if ((probe.flags & 0x1000) != 0)
                            d1000 = abs((int)probe.wA - neg16);
                        if (ent != NULL && ent->id == probe.w4
                            || d4000 > 0x30 && ((probe.flags & 0x4000) == 0
                                || neg16 <= (int)probe.w8)) {
                            if (d1000 <= 0x30
                                || ((probe.flags & 0x1000) != 0 && neg16 > (int)probe.wA)) {
                                if (ent != NULL && ent->id == probe.w4) {
                                    self->x -= ent->adjust_x;
                                    self->z += ent->adjust_y;
                                }
                                dir = (unsigned char)fn_40cb80(probe.flags, 1);
                            }
                        } else {
                            dir = (unsigned char)fn_40cb80(probe.flags, 0);
                        }
                        switch (dir) {
                        case 1: self->z += -14; break;
                        case 2: self->z += 14; break;
                        case 3: self->x += 14; break;
                        case 4: self->x += -14; break;
                        case 5: self->s2 = 0; break;
                        case 6: self->s2 = 0; break;
                        }
                    }
                }
            }
        }
        self->px = self->x;
        self->py = self->y;
        self->pz = self->z;
        return 0;
    }

    fn_42e740((int)g_00a37c6c, 0x2666, 2, 0);
    fn_424b60(&self->x, 0x25, self->field44, 0);
    fn_424b60(&self->x, 0x29, 0, 0);
    fn_424b60(&self->x, 0x24, self->field44, 0);
    fn_42e740((int)g_00a37c40, 0x2666, 2, 0);
    g_00a2d890 = (int)self->x;
    g_00a2d894 = (int)self->y;
    g_00a2d898 = (int)self->z;

    {
        Obj312e4 **p;

        p = g_00a312e4;
        do {
            Obj312e4 *o = *p;
            if (o != NULL) {
                if ((o->flags24 & 0x40000000u) != 0) {
                    dx = (int)o->field0c + (int)self->x;
                    dy = (int)o->field0e - (int)self->y;
                    dz = (int)o->field10 - (int)self->z;
                    dist = dx * dx + dy * dy + dz * dz;
                    if (dist < 0x40000) {
                        g_00a2d880 = -(int)o->field0c;
                        g_00a2d884 = (int)o->field0e;
                        g_00a2d888 = (int)o->field10;
                        if (fn_441530(4) == 0) {
                            fn_415290(o, 5);
                        }
                    }
                }
            }
            p++;
        } while ((int)p < (int)&g_00a312e4[432]);
    }

    {
        int i;

        i = 0;
        if (g_004c651c > 0) {
            Obj44bc20 **pp = g_00a2d660;
            do {
                Obj44bc20 *cur = *pp;
                dx = (cur->field200 >> 8) + (int)self->x;
                dy = (cur->field204 >> 4) - (int)self->y;
                dz = (cur->field208 >> 8) - (int)self->z;
                dist = dx * dx + dy * dy + dz * dz;
                if (dist < 0x40000) {
                    g_00a2d880 = -(cur->field200 >> 8);
                    g_00a2d884 = cur->field204 >> 4;
                    g_00a2d888 = cur->field208 >> 8;
                    if (fn_441530(4) == 0) {
                        if (fn_450ae0(cur)) {
                            cur->sub20->field44 = (short)((fn_41ae90(dx, dz) + 0x80) << 4);
                            fn_42f560(cur, 0x12, 0x80000);
                        } else if (cur->id2f2 != 0x15) {
                            fn_430790(cur, 0, 0, 0x23, &self->x);
                        }
                    }
                }
                i++;
                pp++;
            } while (i < g_004c651c);
        }
    }

    {
        Obj6560 *obj;

        fn_4412f0(0, -(int)self->x, (int)self->z, &probe);
        obj = g_004c6560;
        dx = (obj->field200 >> 8) + (int)self->x;
        dy = (obj->field204 >> 4) - (int)self->y;
        dz = (obj->field208 >> 8) - (int)self->z;
        dist = dx * dx + dy * dy + dz * dz;
        if (dist < 0x40000) {
            g_00a2d880 = -(obj->field200 >> 8);
            g_00a2d884 = obj->field204 >> 4;
            g_00a2d888 = obj->field208 >> 8;
            if (fn_441530(4) == 0)
                fn_430790(obj, 0, 0, 0x23, &self->x);
        }
        self->s2 = 0;
        self->s0 = 0;
        fn_424b60(&self->x, 0x2c, 0, 0);
        fn_424b60(&self->x, 0x2c, 0, 1);
        return (int)probe.w4 + 1;
    }
}
