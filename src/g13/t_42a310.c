/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0042a310 (461 B), TU 13, GAME.
 * Semantics: Per-tick particle/quad effect update. If AnimInfo flag
 * 0x20000000 is not set, deactivates. Otherwise advances timer/angle,
 * computes world position from polar offset, builds a billboard quad
 * with random size jitter, fades color at start/end of life, and
 * submits via fn_425880.
 */
#include <stddef.h>

typedef struct SVec { short vx, vy, vz, pad; } SVec;
typedef struct Mat3 { short m[9]; short pad; } Mat3;
typedef struct QuadFx {
    SVec corner[4];
    Mat3 mat;
    SVec pos;
    SVec up;
    unsigned char reserved[0x24];
} QuadFx;

typedef struct AnimInfo {
    unsigned char pad0[4];
    unsigned int flags;
    unsigned char pad1[28];
} AnimInfo;

typedef struct Entity {
    short f00;
    short pad02;
    short idx;
    short life;
    unsigned char pad08[0x0C];
    short x;
    short y;
    short z;
    unsigned char pad1A[0x0C];
    short vy;
    short angle;
    short pad2A;
    short radius;
    short pad2E;
    short angleDelta;
    unsigned char pad32[6];
    short size;
    unsigned char pad3A[4];
    short timer;
    unsigned char pad40[4];
    unsigned int color;
} Entity;

extern AnimInfo *g_00a2fa00;
extern short g_00a5c66a;
extern unsigned int g_00a36614;
extern unsigned short g_00a365e2;
extern unsigned int g_00a2d814;

extern short __fastcall fn_40cff0(int angle);
extern short __fastcall fn_40d010(int angle);
extern int __fastcall fn_418dd0(void);
extern void __fastcall fn_422d50(Mat3 *m);
extern void __fastcall fn_425880(SVec *p3, SVec *p2, SVec *p1, SVec *p0,
                                 unsigned int color, unsigned int t0, unsigned int t1,
                                 int h, int w, unsigned int prim);

void __fastcall t_42a310(Entity *self)
{
    QuadFx q;
    union { unsigned int i; unsigned char b[4]; } col;
    int life;
    int quarter;
    int fade;
    int a;
    int radius;

    if (g_00a2fa00[self->idx - 1].flags & 0x20000000u) {
        if (self->timer == 0) {
            self->f00 = 0;
            return;
        }
        radius = self->radius;
        self->timer--;
        q.pos.vx = self->x + (short)((fn_40cff0(self->angle) * radius) >> 14);
        q.pos.vy = self->y;
        q.pos.vz = self->z + (short)((fn_40d010(self->angle) * radius) >> 14);
        q.up.vx = 0;
        q.up.vy = -g_00a5c66a;
        self->angle += self->angleDelta;
        self->y -= self->vy;
        q.up.vz = 0;

        a = self->size + (short)(fn_418dd0() & 1);
        q.corner[0].vy = a;
        q.corner[2].vy = -a;
        q.corner[3].vy = -a;
        q.corner[1].vx = -a;
        q.corner[3].vx = -a;
        q.corner[1].vy = a;
        q.corner[0].vx = a;
        q.corner[2].vx = a;
        q.corner[0].vz = 0;
        q.corner[1].vz = 0;
        q.corner[2].vz = 0;
        q.corner[3].vz = 0;

        fn_422d50(&q.mat);

        col.i = self->color;
        life = self->life;
        quarter = life / 4;
        fade = self->timer;
        if (fade >= quarter) {
            if (fade <= life - quarter)
                goto draw;
            do {
                fade += quarter;
            } while (0);
            fade -= life;
        }
        {
            col.b[0] = (unsigned char)(col.b[0] * fade / quarter);
            col.b[1] = (unsigned char)(col.b[1] * fade / quarter);
            col.b[2] = (unsigned char)(col.b[2] * fade / quarter);
        }

draw:
        fn_425880(&q.corner[3], &q.corner[2], &q.corner[1], &q.corner[0], col.i,
                  ((unsigned short)g_00a36614 << 16) | 0x8000,
                  (((unsigned int)g_00a365e2 + 0xffffu) << 16) | 0x20803f,
                  0xbf00, 0xbf3f, g_00a2d814);
        return;
    }
    self->f00 = 0;
}
