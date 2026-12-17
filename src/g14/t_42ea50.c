/* cand */
#include <stddef.h>

typedef struct Slot { unsigned char pad00[8]; unsigned short flags; } Slot;
typedef struct Entity {
    unsigned char pad000[0x200];
    int f200;
    unsigned char pad204[0x4];
    int f208;
    unsigned char pad20c[0x3c];
    unsigned int flags;
    int f24c;
    unsigned char pad250[0x44];
    unsigned int f294;
} Entity;
typedef struct Entry {
    Slot *slot;
    Entity *body;
    unsigned char pad08[4];
    short active;
    unsigned char pad0E[6];
} Entry;

extern Entry g_00a37260[24];
extern short g_00a5c660;
extern short g_00a5c664;
extern short g_00a5c66a;

extern int __fastcall fn_41ae40(int x);
extern int __fastcall fn_41ae90(int dx, int dy);
extern void __fastcall fn_42e5c0(int a, short index);
extern void __fastcall fn_42e8f0(int a, int b, int c);
extern int __fastcall fn_42e9c0(int a, int d);

void __fastcall t_42ea50(short index)
{
    int i = index;
    Entity *body = g_00a37260[i].body;
    int dx = (body->f200 >> 8) - (int)g_00a5c660;
    int dy = (body->f208 >> 8) + (int)g_00a5c664;
    int angle = fn_41ae90(dx, dy) + (0x400 - (int)g_00a5c66a);
    int dist;
    int turn;
    int step;

    angle &= 0xFFF;
    if (angle <= -0x800)
        angle += 0x1000;
    else if (angle >= 0x7FF)
        angle -= 0x1000;

    if (angle > 0x800)
        angle = 0x1000 - angle;
    else if (angle < 0)
        angle = -angle;

    dist = fn_41ae40(dx * dx + dy * dy);
    turn = fn_42e9c0((int)g_00a37260[i].slot->flags, dist);
    step = ((short)turn * angle) / 2048;

    if (g_00a37260[i].slot->flags & 0x0002) {
        if (dist > 0x960) {
            fn_42e5c0(0, index);
            return;
        }
        if (!(body->flags & 0x40000) && !(body->f24c & 0x800)) {
            fn_42e5c0(0, index);
            return;
        }
        if (body->flags & 0x10000000) {
            fn_42e5c0(0, index);
            return;
        }
        if (body->flags & 0x80000) {
            unsigned int f = body->f294;
            if ((f & 0x10) || (f & 0x40000000)) {
                fn_42e5c0(0, index);
                return;
            }
        }
    }

    fn_42e8f0(i, step, turn - step);
}
