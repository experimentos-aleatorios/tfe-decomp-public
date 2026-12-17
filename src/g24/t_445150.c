#include <math.h>
/* PORT NOTES:
 * Target: PC.EXE VA 0x00445150..0x0044569f (TU 24, GAME).
 * void __cdecl t_445150(void); FPO frame sub esp,0x10; saves ebx/ebp/esi/edi.
 * Pass 1 walks 32 entity records (stride 0x7c) based at g_00a2fc2c:
 *   - per-axis sinusoid integration for x/y/z (flags 0x40/0x80/0x100 gate),
 *   - apply movement via fn_444a50, update sub-object + aux transforms,
 *   - camera follow / shake bookkeeping (g_004c6560),
 *   - wall-bounce timers with timeout re-aim (goto apply),
 *   - optional item pickup via fn_414980.
 * Pass 2 walks the same 32 records (flag word at g_00a2fc56) and calls
 *   fn_445000 for active entities that have no pending bound.
 * The per-axis blocks use the es base (g_00a2fc2c) with signed offsets so the
 * generated addressing matches the original field layout of the 0x7c record.
 */

typedef struct Obj445150 {
    unsigned char _p0[0x0a];
    short f0a;
    short f0c;
    short f0e;
    short f10;
    short f12;
    short f14;
} Obj445150;

typedef struct Aux445150 {
    unsigned char _p0[0x0c];
    short f0c;
    short f0e;
    short f10;
    short f12;
    unsigned char _p14[0x1a - 0x14];
    short f1a;
    short f1c;
    unsigned char _p1e[0x2e - 0x1e];
    unsigned char f2e;
    unsigned char f2f;
} Aux445150;

typedef struct Cam445150 {
    unsigned char _p0[0x248];
    unsigned char f248;
    unsigned char _p249[0x294 - 0x249];
    unsigned int f294;
    unsigned char _p298[0x2b6 - 0x298];
    short f2b6;
    short f2b8;
    short f2ba;
    short f2bc;
    unsigned char _p2be[0x2ec - 0x2be];
    unsigned char f2ec;
} Cam445150;

typedef struct Item_414980 {
    unsigned char _p0[0x2c];
    unsigned char f2c;
} Item_414980;

typedef struct Flag445150 {
    unsigned short f0 : 6;
    short f6 : 1;
    short f7 : 1;
    short f8 : 1;
    unsigned short f9 : 7;
} Flag445150;

typedef struct Row445150 {
    Obj445150 *sub;            /* 0x00 */
    unsigned char pad04[0x34];
    short f38;                 /* 0x38 */
    unsigned char pad3a[2];
    short f3c;                 /* 0x3c */
    short f3e;                 /* 0x3e */
    unsigned char pad40[2];
    short f42;                 /* 0x42 */
    unsigned char pad44[0x24];
    short f68;                 /* 0x68 */
    unsigned char pad6a[2];
    short f6c;                 /* 0x6c */
} Row445150;

extern int g_004c6538;
extern Cam445150 *g_004c6560;
extern unsigned char g_00a2fc2c[];
extern unsigned char g_00a2fc56[]; /* flag-word view of the 0x7c records */
extern short __fastcall fn_40d010(int x);
extern Item_414980 *__fastcall fn_414980(int key);
extern void __fastcall fn_444a50(Obj445150 *o, int dx, int dy, int dz);
extern void __fastcall fn_445000(void *ent);

void t_445150(void)
{
    unsigned char *es;
    unsigned char *s;
    int flags;
    int count;
    int n;
    int dx;
    int dy;
    int z;
    int f40;
    int f80;
    int f100;
    Cam445150 *cam;
    Aux445150 *a1;
    Aux445150 *a2;
    Row445150 *row;

    es = g_00a2fc2c;
    count = 0x20;
    do {
        row = (Row445150 *)(es - 0x50);
        flags = *(short *)(es + 0x2a);
        if (flags == 0) goto next;
        if (!(flags & 1)) goto next;
        if (flags & 0x400) goto next;

        if (flags & 0x40) {
            dx = 0;
        } else {
            if (*(short *)(es + 6) != 0) {
                int t;
                short d;
                t = ((int)fn_40d010(*(short *)es) + 0x4000)
                    * ((int)*(short *)(es - 0x18) - (int)*(short *)(es - 0x12)) >> 15;
                d = (short)(t - *(short *)(es + 0xc));
                *(short *)es += *(short *)(es + 6);
                *(short *)(es + 0xc) = (short)t;
                *(short *)(es - 6) = d;
            }
            dx = *(short *)(es - 6);
        }

        if (flags & 0x80) {
            dy = 0;
        } else {
            if (*(short *)(es + 8) != 0) {
                int t;
                short d;
                t = ((int)fn_40d010(*(short *)(es + 2)) + 0x4000)
                    * ((int)*(short *)(es - 0x16) - (int)*(short *)(es - 0x10)) >> 15;
                d = (short)(t - *(short *)(es + 0xe));
                *(short *)(es + 2) += *(short *)(es + 8);
                *(short *)(es + 0xe) = (short)t;
                *(short *)(es - 4) = d;
            }
            dy = *(short *)(es - 4);
        }

        if (flags & 0x100) {
            z = 0;
        } else {
            if (*(short *)(es + 0xa) != 0) {
                int t;
                short d;
                t = ((int)fn_40d010(*(short *)(es + 4)) + 0x4000)
                    * ((int)*(short *)(es - 0x14) - (int)*(short *)(es - 0xe)) >> 15;
                d = (short)(t - *(short *)(es + 0x10));
                *(short *)(es + 4) += *(short *)(es + 0xa);
                *(short *)(es + 0x10) = (short)t;
                *(short *)(es - 2) = d;
            }
            z = *(short *)(es - 2);
        }

apply:
        flags = *(short *)(es + 0x2a);
        a2 = 0;
        a1 = 0;
        if (*(Aux445150 **)(es - 0x4c)) a1 = *(Aux445150 **)(es - 0x4c);
        if (*(Aux445150 **)(es - 0x48)) a2 = *(Aux445150 **)(es - 0x48);

        fn_444a50(*(Obj445150 **)(es - 0x50), dx, dy, z);
        (*(Obj445150 **)(es - 0x50))->f0c += z;
        (*(Obj445150 **)(es - 0x50))->f0a += dx;
        *(short *)(es + 0x1a) += dy;
        *(short *)(es + 0x22) += dy;
        *(short *)(es + 0x14) = dy;
        cam = g_004c6560;
        *(short *)(es + 0x12) = (short)-dx;
        *(short *)(es + 0x16) = z;

        if (cam != 0) {
            if (*(short *)(es + 0x28) == cam->f2bc) {
                if (dy > 0) {
                    if ((cam->f294 & 0x1000) || (cam->f248 & 0x20)) {
                        if (cam->f2ec == 0) {
                            cam->f2b8 += dy;
                            cam->f2ba += dy;
                        }
                    }
                }
                if (!(cam->f294 & 0x1000) && !(cam->f248 & 0x20)) {
                    if (cam->f2ec == 0)
                        cam->f2b6 += dy;
                }
                if (*(short *)(es + 0x2a) & 0x800)
                    cam->f2ba += dy;
            }
        }

        (*(Obj445150 **)(es - 0x50))->f0e -= dx;
        (*(Obj445150 **)(es - 0x50))->f10 -= dx;
        (*(Obj445150 **)(es - 0x50))->f12 += z;
        (*(Obj445150 **)(es - 0x50))->f14 += z;

        if (a1 != 0) {
            short ax, d2;
            a1->f0c -= dx;
            ax = a1->f0c;
            a1->f0e -= dy;
            d2 = a1->f0e;
            a1->f10 += z;
            a1->f12 = ax;
            a1->f1c = d2;
            d2 = a1->f10;
            a1->f1a = d2;
            a1->f2e = (unsigned char)((int)ax / 512);
            a1->f2f = (unsigned char)((int)d2 / 512);
        }

        if (a2 != 0) {
            short ax, d2;
            a2->f0c -= dx;
            ax = a2->f0c;
            a2->f12 = ax;
            a2->f0e -= dy;
            d2 = a2->f0e;
            a2->f10 += z;
            a2->f1c = d2;
            d2 = a2->f10;
            a2->f2e = (unsigned char)((int)ax / 512);
            a2->f1a = d2;
            a2->f2f = (unsigned char)((int)d2 / 512);
        }

        f40 = flags & 0x40;
        if (f40 == 0) {
            if (*(short *)(es - 0x18) != 0 || *(short *)(es - 0x12) != 0) {
                short h;
                int v;
                v = (int)row->sub->f0a;
                v -= (int)row->f68;
                h = *(short *)(es - 0x18);
                if (v > (int)h || v < (int)row->f3e) {
                    if (!(flags & 4)) {
                        if (*(short *)(es + 6) == 0)
                            *(short *)(es - 6) = -*(short *)(es - 6);
                    }
                    *(unsigned short *)(es + 0x2a) |= 0x40;
                    *(int *)(es - 0x24) = g_004c6538;
                }
            }
        }

        f80 = flags & 0x80;
        if (f80 == 0) {
            if (*(short *)(es - 0x16) != 0 || *(short *)(es - 0x10) != 0) {
                short v;
                v = *(short *)(es + 0x1a);
                if (v > *(short *)(es - 0x16) || v < *(short *)(es - 0x10)) {
                    if (!(flags & 4)) {
                        if (*(short *)(es + 8) == 0)
                            *(short *)(es - 4) = -*(short *)(es - 4);
                    }
                    *(unsigned short *)(es + 0x2a) |= 0x80;
                    *(int *)(es - 0x20) = g_004c6538;
                }
            }
        }

        f100 = flags & 0x100;
        if (f100 == 0) {
            if (*(short *)(es - 0x14) != 0 || *(short *)(es - 0xe) != 0) {
                short h;
                int v;
                v = (int)row->sub->f0c;
                v -= (int)row->f6c;
                h = *(short *)(es - 0x14);
                if (v > (int)h || v < (int)row->f42) {
                    if (!(flags & 4)) {
                        if (*(short *)(es + 0xa) == 0)
                            *(short *)(es - 2) = -*(short *)(es - 2);
                    }
                    *(unsigned short *)(es + 0x2a) |= 0x100;
                    *(int *)(es - 0x1c) = g_004c6538;
                }
            }
        }

        if (flags & 0x20) {
            if (*(short *)(es + 0x24) != 0) {
                Item_414980 *item;
                item = fn_414980(*(short *)(es + 0x24));
                if (item != 0) {
                    *(unsigned short *)(es + 0x2a) ^= 1;
                    if (item->f2c & 8)
                        item->f2c &= ~8;
                    else if (item->f2c & 4)
                        item->f2c &= ~4;
                    goto next;
                }
            }
        }

        if (flags & 0x10) goto next;

        if (f40 != 0) {
            if (g_004c6538 - *(int *)(es - 0x24) > (int)*(short *)(es - 0xc)) {
                ((Flag445150 *)(es + 0x2a))->f6 = 0;
                if (flags & 4) {
                    int d;
                    d = (int)row->f38 - (int)row->f3e;
                    dx = d;
                    if ((int)row->sub->f0a - (int)row->f68 > (int)row->f38)
                        dx = -d;
                    dy = 0;
                    z = 0;
                    goto apply;
                }
            }
        }

        if (f80 != 0) {
            if (g_004c6538 - *(int *)(es - 0x20) > (int)*(short *)(es - 0xa)) {
                ((Flag445150 *)(es + 0x2a))->f7 = 0;
                if (flags & 4) {
                    int d;
                    d = (int)*(short *)(es - 0x16) - (int)*(short *)(es - 0x10);
                    dy = d;
                    if (*(short *)(es + 0x1a) > *(short *)(es - 0x16))
                        dy = -d;
                    dx = 0;
                    z = 0;
                    goto apply;
                }
            }
        }

        if (f100 != 0) {
            if (g_004c6538 - *(int *)(es - 0x1c) > (int)*(short *)(es - 8)) {
                ((Flag445150 *)(es + 0x2a))->f8 = 0;
                if (flags & 4) {
                    int d;
                    d = (int)row->f3c - (int)row->f42;
                    z = d;
                    if ((int)row->sub->f0c - (int)row->f6c > (int)row->f3c)
                        z = -d;
                    dx = 0;
                    dy = 0;
                    goto apply;
                }
            }
        }

    next:
        es += 0x7c;
        count--;
    } while (count != 0);

    s = g_00a2fc56;
    n = 0x20;
    do {
        short fl = *(short *)s;
        if (fl & 1) {
            if (!(fl & 0x400)) {
                if (*(short *)(s - 0x30) != 0 || *(short *)(s - 0x2c) != 0)
                    fn_445000(s - 0x7a);
            }
        }
        s += 0x7c;
    } while (--n);
}
