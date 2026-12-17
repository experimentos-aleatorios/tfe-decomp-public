#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/* PORT NOTES:
 * probes/r_40ed40/cand.c -- Clean C reconstruction of 0x0040ed40.
 * Target: PC.EXE VA 0x0040ed40..0x0040ef7a (570 B, TU 0 / GAME).
 * Signature: void __fastcall t_40ed40(MotionEntity *e, int delta)
 */
#include <stddef.h>

typedef struct MotionEntity {
    unsigned char pad00[0x24];
    unsigned char *anim;             /* 0x24 */
    unsigned char pad28[0x220];
    unsigned int flags;              /* 0x248 */
    unsigned char pad24c[0x20];
    int last_time;                   /* 0x26c */
    unsigned char pad270[0x30];
    short speed;                     /* 0x2a0 */
    short vel_x;                     /* 0x2a2 */
    short vel_y;                     /* 0x2a4 */
    short base_z;                    /* 0x2a6 */
    short z;                         /* 0x2a8 */
    short x;                         /* 0x2aa */
    short y;                         /* 0x2ac */
    short delta_x;                   /* 0x2ae */
    short delta_y;                   /* 0x2b0 */
    unsigned char pad2b2[0x28];
    short time_delta;                /* 0x2da */
    unsigned char pad2dc[0x14];
    unsigned char accel;             /* 0x2f0 */
    unsigned char pad2f1[0x14];
    unsigned char state;             /* 0x305 */
    unsigned char pad306[0x2e];
    int time;                        /* 0x334 */
} MotionEntity;

extern short __fastcall fn_40cff0(int angle);
extern short __fastcall fn_40d010(int angle);
extern int __fastcall fn_448a30(int which);

void __fastcall t_40ed40(MotionEntity *e, int delta)
{
    if (e->speed != 0) {
        int step;
        int old_z;
        int old_y;
        int speed;
        int old_x;

        step = delta - e->time_delta;
        speed = e->speed;
        old_y = e->y;
        old_z = e->base_z;
        old_x = e->x;

        e->x = (short)((e->vel_x * step) / 600);
        e->y = (short)((e->vel_y * step) / 600);
        e->z = (short)((speed * step - ((int)e->accel * step * step) / 3) / 600);

        if (e->flags & 0x800u) {
            int r1;
            int r2;

            r1 = (int)fn_40cff0(0x1900) * e->x - (int)fn_40d010(0x1900) * e->z;
            r2 = (int)fn_40d010(0x1900) * e->x + (int)fn_40cff0(0x1900) * e->z;
            e->x = (short)(r1 >> 14);
            e->z = (short)(r2 >> 14);
        }

        e->z = (short)(e->z + old_z);

        if (e->flags & 1u) {
            unsigned char st;
            st = e->state;
            if (st == 12 || st == 13 || st == 14) {
                if (fn_448a30(1)) {
                    e->delta_x = (short)(e->x - old_x);
                } else if (fn_448a30(2)) {
                    e->delta_x = (short)(old_x - e->x);
                } else {
                    e->delta_x = 0;
                }
            } else {
                goto calc_dx;
            }
        } else {
calc_dx:
            e->delta_x = (short)(e->x - old_x);
        }

        e->delta_y = (short)(e->y - old_y);
    } else if (e->flags & 0x2000u) {
        int elapsed;
        int val;

        elapsed = e->time - e->last_time;
        val = elapsed * (unsigned char)e->anim[5];
        e->delta_x = (short)((e->vel_x * val) >> 16);
        e->delta_y = (short)((e->vel_y * val) >> 16);
        e->last_time = e->time;
    }
}
