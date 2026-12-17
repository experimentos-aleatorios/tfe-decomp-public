/* PORT NOTES */
#include <stddef.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct AnimInfo {
    unsigned char pad0[4];
    unsigned int flags;
    unsigned char pad8[28];
} AnimInfo;

typedef struct Ctx44 {
    unsigned char pad0[0x2bc];
    short idx;
} Ctx44;

typedef struct Slot {
    u8 flags;
    u8 pad01;
    u8 angle_a;
    u8 angle_b;
    u16 v0;
    u16 v1;
    u16 v2;
    u16 tail;
    u8 pad0c[0x0f];
    u8 field_1b;
} Slot;

typedef struct Flags16 {
    short flags;
    short pad_02;
} Flags16;

extern AnimInfo *g_00a2fa00;
extern u8 *g_00a31f90;
extern short g_00a371dc;
extern short g_00a371de;
extern u32 g_00a5c790;
extern u32 g_00a5c794;
extern Flags16 g_00a5c7b4;
extern u8 g_00a5c7b5;
extern u16 g_00a5c7c0;
extern u16 g_00a5c7c2;
extern u16 g_00a5c7c4;
extern u16 g_00a5c7c8;
extern u16 g_00a5c7ca;
extern u16 g_00a5c7cc;
extern u8 g_00a5c7d0;
extern u8 g_00a5c7d1;
extern u16 g_00a5c7d4;
extern u16 g_00a5c7d6;

extern void __fastcall fn_44cf50(Ctx44 *ctx);

void __fastcall t_44cf90(Ctx44 *ent)
{
    u8 *slots;
    u32 flags;
    Slot *rec;
    int slot;
    u32 v;

    flags = *(u32 *)&g_00a5c7b4;
    slots = g_00a31f90;

    if ((short)(flags & 0x1000)) {
        fn_44cf50(ent);
        flags = *(u32 *)&g_00a5c7b4;
        if (!(short)(flags & 0x2000))
            return;
    }

    if (!ent)
        return;

    v = g_00a2fa00[ent->idx].flags;
    slot = (int)((v >> 4) & 0x3f);
    if (!slot)
        return;

    rec = (Slot *)(slots + slot * 28 + 0x10);
    if (!(rec->flags & 1))
        return;

    g_00a5c7d0 = (u8)slot;
    {
        int t = rec->angle_a * 8192;
        g_00a5c7c8 = (u16)(t / 360);
    }
    {
        int t = rec->angle_b * 8192;
        g_00a5c7cc = 0;
        g_00a5c7ca = (u16)(t / 360);
    }
    g_00a5c7c0 = rec->v0;
    g_00a5c7c2 = rec->v1;
    g_00a5c7c4 = rec->v2;
    g_00a5c7d4 = rec->tail;
    if (g_00a5c7d4) {
        g_00a5c7d6 = rec->v1;
        g_00a5c7d1 = rec->field_1b;
    }

    if ((short)(flags & 0x2000)) {
        short t = g_00a371de;
        g_00a5c7b4.flags &= ~0x4000;
        flags = *(u32 *)&g_00a5c7b4;
        g_00a371dc = t;
        g_00a5c790 = 5;
        g_00a5c794 = 2;
    }

    g_00a5c7b4.flags = (short)((flags & 0xffffdfff) | 0x1000);
}
