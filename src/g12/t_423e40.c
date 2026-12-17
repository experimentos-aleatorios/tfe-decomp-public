/*
 * src/game/t_423e40.c -- Clean C reconstruction of PC.EXE VA 0x00423e40.
 *
 * PORT NOTES:
 * - __fastcall: entity in ECX, out in EDX, kind and packed angle on stack (ret 8).
 * - Tail-duplicated epilogues for kind==9 call vs global label store.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct GlobalNode {
    int   unused0;
    void *target;
} GlobalNode;

typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[2];
    unsigned short flags16;
    unsigned char pad5[2];
    short fieldA;
    short fieldC;
    unsigned char padE[22];
} AnimInfo;

typedef struct Entity {
    char pad00[0x0c];
    short x;
    char pad0e[2];
    short y;
    char pad12[0x1b];
    unsigned char count;
    unsigned char cell_x;
    unsigned char cell_y;
    char pad30[2];
    unsigned short ids[1];
} Entity;

typedef struct Output {
    short kind_value;
    char pad02[2];
    short facing;
    short height;
    int unused;
    Entity *entity;
    GlobalNode *info;
    char pad14[0x22];
    short label;
    char pad38[4];
    short width;
    short depth;
    char pad40[4];
    int kind;
} Output;

extern GlobalNode *g_00a31a04;
extern int g_00a2f0c0;
extern int g_00a2f0c4;
extern AnimInfo *g_00a2fa00;
extern short g_00a5c660;
extern short g_00a5c664;
extern int g_00a5c760;
extern int g_00a5c768;
extern unsigned short g_00a365f2;

extern short __fastcall fn_44f5f0(void *target, int mode);

void __fastcall t_423e40(Entity *entity, Output *out, int kind, int angle)
{
    int i;
    AnimInfo *anims;
    unsigned short *p;
    int dx;
    int dy;
    int distance;
    int a;
    int k;
    int hi_angle;
    int lo_angle;

    i = 0;
    out->info = g_00a31a04;
    if (g_00a31a04 == 0) {
        return;
    }

    out->unused = i;
    out->entity = entity;

    if ((int)entity->cell_x < g_00a2f0c0 - 5 ||
        (int)entity->cell_x > g_00a2f0c0 + 5 ||
        (int)entity->cell_y < g_00a2f0c4 - 5 ||
        (int)entity->cell_y > g_00a2f0c4 + 5) {
        return;
    }

    if (entity->count > 1) {
        i = 0;
        if (i < (unsigned char)entity->count) {
            anims = g_00a2fa00;
            p = entity->ids;
            while (i < entity->count) {
            if ((anims[*p].flags16 & 0x2000) == 0) {
                i++;
                p++;
            } else {
                break;
            }
        }
        }
        if (i == entity->count) {
            return;
        }
    }

    dx = (int)g_00a5c660 - (int)entity->x;
    dy = (int)entity->y + (int)g_00a5c664;
    distance = dx * g_00a5c760 - dy * g_00a5c768;
    if (distance < 0 || distance > 0x160000) {
        return;
    }

    a = angle;
    k = kind;
    hi_angle = a;
    lo_angle = a & 0xffff;
    lo_angle <<= 12;

    out->kind_value = 9;
    out->kind = k;
    hi_angle = (hi_angle >> 16) & 0xffff;
    out->facing = (short)(lo_angle / 360);
    if (hi_angle != 0) {
        out->height = (short)(hi_angle + hi_angle);
    } else {
        out->height = 480;
    }

    out->width = 96;
    out->depth = 32;

    if (kind == 9) {
        out->label = fn_44f5f0(out->info->target, 0);
        return;
    }
    out->label = (short)g_00a365f2;
}
