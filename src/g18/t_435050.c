/*
 * probes/r_435050/cand.c
 */
typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[6];
    short fieldA;
    short fieldC;
    unsigned char padE[22];
} AnimInfo;

typedef struct Obj {
    unsigned char pad0[0x248];
    unsigned int field248;
    unsigned char pad1[0x48];
    unsigned int field294;
    unsigned char pad2[0x24];
    short field2bc;
} Obj;

extern AnimInfo *g_00a2fa00;
extern short g_00a36630;
extern short g_00a36632[];
extern short g_00a36634[];
extern short g_00a3665c[];

void __fastcall t_435050(Obj *obj)
{
    short id;
    short idx;

    if (obj->field248 & 0x00600400)
        return;
    if (obj->field294 & 0x00001000)
        return;

    if (obj->field248 & 0x00010000) {
        id = obj->field2bc;
        if (g_00a2fa00[id].field0 & 0x08000000)
            return;
    } else {
        id = obj->field2bc;
        if (g_00a2fa00[id].field0 & 0x40000000)
            return;
    }

    idx = g_00a36630;
    if (idx != 0) {
        if (id == g_00a36632[idx])
            return;
    } else {
        if (id == g_00a36632[20])
            return;
    }

    {
        short *ids = g_00a36634 + idx;
        *ids = id;
    }
    {
        short *flags = g_00a3665c + g_00a36630;
        *flags = (short)((obj->field248 >> 16) & 1);
    }
    g_00a36630++;
    if (g_00a36630 == 20)
        g_00a36630 = 0;
}
