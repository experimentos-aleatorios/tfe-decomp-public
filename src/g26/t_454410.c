/*
 * PORT NOTES (PC.EXE @ 0x00454410, g26):
 * - __fastcall (Actor454410 *actor, Ledge454410 *ledge, int arg3, int *p_y).
 * - Checks global/actor/ledge/AnimEntry36 flags and vertical ledge geometry,
 *   populates collision probe globals g_00a2d880..98, and calls fn_441530(0x280)
 *   and optionally fn_441530(4) to snap *p_y to a ledge (returning 0, 1, or 2).
 * - Uses MSVC 5.0 abs() intrinsic from <stdlib.h> for cdq/xor/sub sequence.
 */
#include <stdlib.h>

typedef struct Actor454410 {
    unsigned char pad_0[0x24c];
    unsigned int flags_24c;
    unsigned char pad_250[0x66];
    short s_2b6;
    short s_2b8;
    unsigned char pad_2ba[6];
    short s_2c0;
} Actor454410;

typedef struct Ledge454410 {
    unsigned int flags;
    short key;
    short s_6;
    short s_8;
    short s_a;
} Ledge454410;

typedef struct AnimEntry454410 {
    int f0;
    unsigned int flags;
    unsigned char pad[28];
} AnimEntry454410;

extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;
extern int g_00a2d8a4;
extern AnimEntry454410 *g_00a2fa00;
extern unsigned char g_00a5c7b4;
extern int g_00a692c4;
extern int g_00a692cc;
extern int g_00a692f4;
extern int g_00a692fc;
extern unsigned char g_00a69358;

extern int __fastcall fn_441530(int arg);
extern void *__fastcall fn_445950(int key);

int __fastcall t_454410(Actor454410 *actor, Ledge454410 *ledge, int arg3, int *p_y)
{
    int y = *p_y;
    int top = actor->s_2b8 + actor->s_2b6 + 150;
    unsigned int f;

    if (!(g_00a5c7b4 & 0x80)) {
        return 0;
    }
    if (actor->flags_24c & 0x20000) {
        return 0;
    }
    if (ledge->flags & 0x800) {
        return 0;
    }
    if (fn_445950(ledge->key) != 0) {
        return 0;
    }

    f = g_00a2fa00[ledge->key].flags & 0xc00000;
    if (f == 0x400000 || f == 0x800000) {
        return 0;
    }
    if (!(g_00a69358 & 2)) {
        return 0;
    }
    if (!(ledge->flags & 0x2000)) {
        return 0;
    }
    if (ledge->flags & 0x1000) {
        if (top >= ledge->s_a) {
            return 0;
        }
        if (ledge->s_a - ledge->s_6 <= 32) {
            return 0;
        }
    }
    if (ledge->flags & 0x4000) {
        if (ledge->s_6 - ledge->s_8 <= 32) {
            return 0;
        }
    }

    g_00a2d880 = -g_00a692c4;
    g_00a2d884 = -y;
    g_00a2d888 = g_00a692cc;
    g_00a2d890 = (-g_00a692f4) >> 8;
    g_00a2d894 = -arg3;
    g_00a2d898 = g_00a692fc >> 8;

    if (fn_441530(0x280)) {
        if (actor->s_2c0 > 50) {
            return 0;
        }
        if (abs(*p_y - g_00a2d8a4) > 48) {
            return 0;
        }
        *p_y = g_00a2d8a4;
        return 1;
    }

    if (y > ledge->s_6 && y - ledge->s_6 <= 200) {
        g_00a2d884 = -ledge->s_6;
        if (fn_441530(4)) {
            if ((ledge->flags & 0x1000) && y < ledge->s_a + 30) {
                if (abs(*p_y - ledge->s_a - 30) <= 48) {
                    *p_y = ledge->s_a + 30;
                    return 2;
                }
            }
        } else {
            if (abs(*p_y - ledge->s_6) <= 48) {
                *p_y = ledge->s_6;
                return 1;
            }
        }
    }

    if (ledge->flags & 0x4000) {
        if (y > ledge->s_8 && y < ledge->s_8 + 30) {
            if (abs(*p_y - ledge->s_8 - 30) <= 48) {
                *p_y = ledge->s_8 + 30;
                return 2;
            }
        }
    }

    return 0;
}
