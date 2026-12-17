/* PORT NOTES:
 * Target: PC.EXE VA 0x00426b10 (784 B span, TU 13).
 * __fastcall(ecx=first, edx=s). Proximity checks against g_00a312e4 objects,
 * g_00a2d660 list, and g_004c6560, then spawns effects and clears spark chain.
 */
typedef struct Obj { char pad0[0x0c]; short f0c; short f0e; short f10; char pad1[0x12]; unsigned int flags24; } Obj;
typedef struct Obj2 { char pad0[0x200]; int f200; int f204; int f208; char pad1[0x48]; int f254; } Obj2;
typedef struct TSpark { short alive; char pad0[0x12]; short x; short y; short z; short alive2; char pad1[0x06]; short link; char pad2[0x10]; short count; } TSpark;
typedef struct SparkNode { short alive; char pad0[0x20]; short link; char pad1[0x24]; } SparkNode;
extern int g_004c651c;
extern Obj2 *g_004c6560;
extern Obj2 *g_00a2d660[];
extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;
extern Obj *g_00a312e4[432];
extern SparkNode *g_00a366ac;
extern short g_00a37c40;
extern int __fastcall fn_441530(int a);
extern void __fastcall fn_415290(Obj *o, int x);
extern int __fastcall fn_450ae0(Obj2 *o);
extern void __fastcall fn_42f560(Obj2 *o, int a, int b);
extern void __fastcall fn_430790(Obj2 *o, int a, int b, int c, void *d);
extern Obj *__fastcall fn_424b60(void *a, int b, int c, int d);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern void __fastcall fn_41ae10(int a);

void __fastcall t_426b10(Obj2 *first, TSpark *s)
{
    Obj **p;
    int i;
    int dx;
    int dy;
    int dz;
    int dist;
    unsigned int color;
    Obj *ret;
    int n;

    g_00a2d890 = s->x;
    p = g_00a312e4;
    g_00a2d894 = s->y;
    g_00a2d898 = s->z;
    do {
        Obj *o = *p;
        if (o) {
            if (o->flags24 & 0x40000000) {
                dx = (int)o->f0c + s->x;
                dy = (int)o->f0e - s->y;
                dz = (int)o->f10 - s->z;
                dist = dx * dx + dy * dy + dz * dz;
                if (dist < 0x10000) {
                    g_00a2d880 = -(int)o->f0c;
                    g_00a2d884 = (int)o->f0e;
                    g_00a2d888 = (int)o->f10;
                    if (fn_441530(4) == 0) {
                        fn_415290(*p, 5);
                    }
                }
            }
        }
        p++;
    } while ((int)p < (int)&g_00a312e4[432]);

    i = 0;
    if (g_004c651c > 0) {
        Obj2 **pp = g_00a2d660;
        do {
            Obj2 *cur = *pp;
            dx = (cur->f200 >> 8) + s->x;
            dy = (cur->f204 >> 4) - s->y;
            dz = (cur->f208 >> 8) - s->z;
            dist = dx * dx + dy * dy + dz * dz;
            if (dist < 0x10000) {
                g_00a2d880 = -(cur->f200 >> 8);
                g_00a2d884 = cur->f204 >> 4;
                g_00a2d888 = cur->f208 >> 8;
                if (fn_441530(4) == 0) {
                    if (first == *pp && fn_450ae0(first)) {
                        fn_42f560(first, 0x12, 0x80000);
                    } else {
                        fn_430790(*pp, 0, 0, 0x23, &s->x);
                    }
                }
            }
            i++;
            pp++;
        } while (i < g_004c651c);
    }

    {
        dx = (g_004c6560->f200 >> 8) + s->x;
        dy = (g_004c6560->f204 >> 4) - s->y;
        dz = (g_004c6560->f208 >> 8) - s->z;
        dist = dx * dx + dy * dy + dz * dz;
        if (dist < 0x10000) {
            g_00a2d880 = -(g_004c6560->f200 >> 8);
            g_00a2d884 = g_004c6560->f204 >> 4;
            g_00a2d888 = g_004c6560->f208 >> 8;
            if (fn_441530(4) == 0) {
                fn_430790(g_004c6560, 0, 0, 0x23, &s->x);
            }
        }
    }

    if (first) {
        color = first->f254;
    } else {
        color = 0x404040;
    }
    ret = fn_424b60(&s->x, 0x24, (int)color, 0);
    fn_42e740(g_00a37c40, 0x2666, 3, ret);
    s->alive2 = 4;
    if (first) {
        color = first->f254;
    } else {
        color = 0x404040;
    }
    fn_424b60(&s->x, 7, (int)color, 0);
    fn_41ae10(0);
    s->alive = 0;
    n = s->count;
    while (n > 0) {
        n--;
        ((SparkNode *)((char *)g_00a366ac + s->link * 0x48))->alive = 0;
        s = (TSpark *)((char *)g_00a366ac + s->link * 0x48);
    }
}
