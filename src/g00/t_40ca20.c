#include <stdio.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE 0x0040ca20 (TU 0, GAME), 223 B code / 224 B span.
 * - Initializes entity animation offsets from g_00a2fa00[idx], updates
 *   flags/orientation on bit 0x2000000, and syncs camera/state if flags & 1.
 */
typedef struct AnimInfo {
    unsigned int field0;
    unsigned int field4;
    short field8;
    short fieldA;
    short fieldC;
    unsigned char pad[22];
} AnimInfo;

typedef struct EntF20Sub {
    unsigned char pad00[0x40];
    short f40;
} EntF20Sub;

typedef struct EntF20 {
    unsigned char pad00[0x4];
    EntF20Sub *sub;
    unsigned char pad08[0x3c];
    short f44;
} EntF20;

typedef struct Entity {
    unsigned char pad000[0x20];
    EntF20 *f20;
    unsigned char pad024[0x1dc];
    int f200;
    unsigned char pad204[0x4];
    int f208;
    unsigned char pad20c[0xc];
    short f218;
    unsigned char pad21a[0x2];
    short f21c;
    unsigned char pad21e[0x2a];
    unsigned int flags;
    unsigned char pad24c[0x48];
    unsigned int f294;
    unsigned char pad298[0x4];
    short f29c;
    short f29e;
    unsigned char pad2a0[0x18];
    short f2b8;
    unsigned char pad2ba[0x30];
    unsigned char f2ea;
    unsigned char f2eb;
    unsigned char pad2ec[0x1];
    unsigned char f2ed;
    unsigned char pad2ee[0x16];
    unsigned char f304;
    unsigned char pad305[0x2];
    unsigned char f307;
    unsigned char pad308[0x7];
    unsigned char f30f;
} Entity;

typedef struct Src { short f0; short f2; short f4; short f6; } Src;
typedef struct Dst {
    short code; short field_02; short field_04; unsigned char _pad06[14];
    short f14; short f16; short f18; unsigned char _pad1a[18];
    short f2c; short f2e; short f30; unsigned char _pad32[6];
    short f38; unsigned char _pad3a[4]; short f3e; unsigned char _pad40[4]; int f44;
} Dst;

extern AnimInfo *g_00a2fa00;
extern short g_00a5c660;
extern short g_00a5c7b4;

extern int __fastcall fn_40cb80(unsigned int flags, int flag);
extern void __fastcall fn_40cc30(Entity *ent, short idx);
extern void __fastcall fn_410ff0(Entity *ent, int flag);
extern void __fastcall fn_41ac40(Src *src, Dst *dst);

void __fastcall t_40ca20(Entity *ent, int idx)
{
    ent->f200 = -g_00a2fa00[idx].fieldA << 8;
    ent->f208 = g_00a2fa00[idx].fieldC << 8;
    ent->f29c = (short)(ent->f200 >> 8);
    ent->f29e = (short)(ent->f208 >> 8);
    fn_410ff0(ent, 0);

    ent->f307 = (unsigned char)fn_40cb80(g_00a2fa00[idx].field0, 0);

    if (g_00a2fa00[idx].field4 & 0x2000000) {
        ent->f20->f44 = (short)((g_00a2fa00[idx].field8 & 0xfff) * 0x4000 - 0x4000);
        if (g_00a2fa00[idx].field8 & 1)
            ent->f20->f44 += (short)0x8000;
        ent->f20->sub->f40 = 0;
    }

    if (ent->flags & 1) {
        fn_41ac40((Src *)ent, (Dst *)&g_00a5c660);
        g_00a5c7b4 &= (short)0xff7f;
        fn_40cc30(ent, (short)idx);
    }
}
