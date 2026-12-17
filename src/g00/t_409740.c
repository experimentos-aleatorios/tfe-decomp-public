#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef struct Obj {
    unsigned char _p0[0x248];
    unsigned char flag;
    unsigned char _p1[0x268 - 0x249];
    int val;
    unsigned char _p2[0x2c0 - 0x26c];
    short cmpval;
    unsigned char _p3[0x2de - 0x2c2];
    short de;
    unsigned char _p4[0x2f2 - 0x2e0];
    unsigned char f2;
    unsigned char _p5[0x305 - 0x2f3];
    unsigned char f5;
    unsigned char _p6[0x309 - 0x306];
    unsigned char f9;
} Obj;

extern unsigned int *g_004b5c58;
extern unsigned char g_004c63c4;

int __fastcall t_409740(Obj *p, int tick)
{
    int step, limit, sum, sde;
    short new_de, old_de;
    unsigned short res, q;
    int dt = tick;

    if (!(*g_004b5c58 & 8)) {
        dt -= p->val;
    } else {
        dt = 2;
    }

    if (p->flag & 1) {
        /* hoisted */
        if (p->f9 != 0 || (p->f5 != 0 && p->cmpval > 0x32)) {
            step = 0x50;
            limit = 0x1b0;
        } else {
            limit = 0x200;
            step = (p->f2 < 2) ? 0xc8 : 0xdc;
        }

        old_de = p->de;
        sde = old_de;
        if (dt * sde > (limit << 6)) {
            step = 0;
        }
        new_de = (short)(old_de + step * dt);
        res = (unsigned short)(((int)((unsigned short)old_de + (unsigned short)new_de) * dt) / 2 + g_004c63c4);
        q = res >> 5;
        g_004c63c4 = (unsigned char)((res - q) << 5);
        p->de = new_de;
        return res;
    } else {
        short v = p->de;
        int d = (v - 0x1e0) / 12;
        p->de = (short)(v - d);
        return (dt * (short)(v - d)) << 5;
    }
}
