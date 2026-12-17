/*
 * probes/r_44f970/cand.c -- reconstruction of 0x0044f970 (354 B)
 */

typedef struct Vec3s {
    short x, y, z;
    short pad;
} Vec3s;

typedef struct {
    Vec3s pos;                     /* 0x000 */
    Vec3s scr;                     /* 0x008 */
    Vec3s proj;                    /* 0x010 */
    Vec3s tgt;                     /* 0x018 */
    char pad20[0x130 - 0x20];
    int rateProj;                  /* 0x130 */
    int ratePos;                   /* 0x134 */
    char pad138[0x170 - 0x138];
    unsigned char mode;            /* 0x170 */
} Actor;

typedef struct {
    char pad00[0x10];
    unsigned char flags;           /* 0x010 */
    char pad11[0x1c - 0x11];
} ModeDesc;                        /* sizeof == 0x1c */

typedef struct {
    char pad00[0x60];
    int f60;                       /* 0x060 */
    char pad64[0x200 - 0x64];
    int camX;                      /* 0x200 */
    int camY;                      /* 0x204 */
    int camZ;                      /* 0x208 */
} Camera;

extern ModeDesc *g_00a31f90;
extern Camera *g_004c6560;

extern void __fastcall fn_40c380(void *self, int arg, int *out);
extern int __fastcall fn_41ae40(int x);
extern int __fastcall fn_41ae90(int dx, int dy);
extern int __fastcall fn_44f870(int a, int b, int shift);

void __fastcall t_44f970(Actor *a)
{
    ModeDesc *modes = g_00a31f90;
    Camera *cam = g_004c6560;
    int buf[4];
    int dx, dy, d, v;

    a->pos.x += (a->tgt.x - a->pos.x) * a->ratePos / 256;
    a->pos.y += (a->tgt.y - a->pos.y) * a->ratePos / 256;
    a->pos.z += (a->tgt.z - a->pos.z) * a->ratePos / 256;

    if (modes[a->mode].flags & 2) {
        fn_40c380(cam, cam->f60, buf);

        dx = (cam->camX >> 8) - a->pos.x;
        dy = (cam->camZ >> 8) + a->pos.z;
        a->proj.y = (short)fn_41ae90(dx, dy);

        d = dx * dx + dy * dy;
        v = ((cam->camY + buf[1]) >> 4) + a->pos.y;
        a->proj.x = (short)fn_41ae90(v, fn_41ae40(d));
    } else {
        a->scr.y = (short)fn_44f870(a->proj.y, a->scr.y, a->rateProj);
        a->scr.x = (short)fn_44f870(a->proj.x, a->scr.x, a->rateProj);
    }

    a->proj.x &= 0xfff;
    a->proj.y &= 0xfff;
    a->proj.z = 0;
    a->scr.x = a->proj.x;
    a->scr.y = a->proj.y;
    a->scr.z = 0;
}
