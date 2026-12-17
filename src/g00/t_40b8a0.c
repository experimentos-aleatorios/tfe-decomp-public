/*
 * probes/r_40b8a0/cand.c
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040b8a0..0x0040ba01 (TU 0, GAME region).
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct Entity {
    unsigned char pad0[0x200];
    int x;
    int y;
    int z;
    unsigned char pad20c[0x0c];
    short velX;
    short velY;
    short velZ;
    unsigned char pad21e[0x7e];
    short tileX;
    short tileY;
    unsigned char pad2a0[0x1e];
    short typeId;
    unsigned char pad2c0[0x31];
    unsigned char flag2f1;
    unsigned char pad2f2[0x12];
    unsigned char state304;
} Entity;

typedef struct HitInfo {
    unsigned char pad0[0x62];
    short offX;
    unsigned char pad64[2];
    short offY;
} HitInfo;

extern int __fastcall fn_4412f0(int dummy0, int x8, int z8, int *out);
extern HitInfo * __fastcall fn_445950(int key);
extern int __fastcall fn_40cb00(Entity *obj, void *other);

void __fastcall t_40b8a0(Entity *ent)
{
    int locals[4];
    short vz, vx, vy;
    int z8, x8;

    vx = ent->velX;
    vz = ent->velZ;
    ent->x = ent->x + vx;
    ent->z = ent->z - vz;
    vy = ent->velY;
    ent->y = ent->y - vy;

    if (ent->velX * ent->velX + ent->velZ * ent->velZ > 0x10000000) {
        ent->velZ = 0;
        ent->velX = 0;
    }

    if (ent->flag2f1) {
        z8 = ent->z >> 8;
        x8 = ent->x >> 8;
        if (fn_4412f0(0, x8, z8, &locals[0]) != 0) {
            if ((locals[0] & 0x140081) != 0x140081) {
                HitInfo *hit = fn_445950(ent->typeId);
                if (hit != 0) {
                    ent->tileX = (short)(ent->tileX + hit->offX);
                    ent->tileY = (short)(ent->tileY + hit->offY);
                    ent->x = (int)ent->tileX << 8;
                    ent->z = (int)ent->tileY << 8;
                }
            }
        }
        ent->tileX = (short)(ent->x >> 8);
        ent->tileY = (short)(ent->z >> 8);
    } else {
        int flag;
        unsigned char st = ent->state304;
        if (st == 0 || st == 0x1b) {
            flag = 1;
        } else {
            flag = 0;
        }
        if (fn_40cb00(ent, (void *)flag) == 0) {
            ent->tileX = (short)(ent->x >> 8);
            ent->tileY = (short)(ent->z >> 8);
        }
    }
}
