#include <stdio.h>

typedef struct AnimInfo {
    unsigned int field0;
    unsigned int field4;
    unsigned char pad8[0x18];
    short *field20;
} AnimInfo;

typedef struct AnimOut {
    unsigned int field0;
    short id;
    short field6;
    short field8;
    short fieldA;
    short fieldC;
    short fieldE;
} AnimOut;

extern AnimInfo *g_00a2fa00;

void __fastcall t_43b0f0(short id, AnimOut *out)
{
    int idx;
    unsigned int flags;
    short *p;

    idx = (short)id;
    out->id = id;
    flags = g_00a2fa00[idx].field0;
    out->field0 = flags;
    p = g_00a2fa00[idx].field20;

    if (out->field0 & 0x4000) {
        out->field8 = p[2];
        out->fieldC = (short)((g_00a2fa00[idx].field4 >> 10) & 0xF);
    }

    if (out->field0 & 0x1000) {
        out->fieldA = p[p[1]];
        out->fieldE = (short)((g_00a2fa00[idx].field4 >> 14) & 0xF);
    }

    if (out->field0 & 0x2000) {
        p = g_00a2fa00[idx].field20;
        p += p[0];
        do {
            out->field6 = *p;
        } while (0);
    }
}
