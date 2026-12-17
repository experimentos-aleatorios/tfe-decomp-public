#include <windows.h>

/* PORT NOTES: t_44ca50 @ 0x0044ca50 (560 B span / 558 B code, TU 24).
 * __fastcall camera soft-follow: decays a timer, on expiry resets and calls
 * fn_4343f0, else computes a target offset from fn_40cff0/fn_40d010 and eases
 * x/y/z toward it. y bias (+100) is common code after the type dispatch.
 */

extern short g_00a365d8;
extern short g_00a5c660;
extern short g_00a5c662;
extern short g_00a5c664;
extern short g_00a5c66a;

extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern void __fastcall fn_4343f0(int x);

typedef struct {
    char pad[0x310];
    short x;
    short y;
    short z;
} Actor;

typedef struct {
    short timer;
    short type;
    Actor *actor;
    int x;
    int y;
    int z;
    int flag;
} Cam;

short __fastcall t_44ca50(Cam *s)
{
    Actor *actor;
    int a, timer, rem;
    short type;
    int ny, nz;

    actor = s->actor;
    --s->timer;
    timer = s->timer;
    if (timer == 0) {
        if (s->flag == 0)
            g_00a365d8++;
        fn_4343f0(s->type);
        return 0;
    }
    {
        int x, y, z;

        x = g_00a5c660;
        type = s->type;
        y = -g_00a5c662;
        z = -g_00a5c664;
        if (type == 0x1c || type == 0x20 || type == 0x1d || type == 0x1f) {
            x += ((fn_40cff0(g_00a5c66a << 4) - fn_40d010(g_00a5c66a << 4)) * 50) >> 14;
            z += (-(fn_40cff0(g_00a5c66a << 4) + fn_40d010(g_00a5c66a << 4)) * 50) >> 14;
            y += 100;
        } else if (type == 0x1e) {
            x += ((fn_40d010(g_00a5c66a << 4) - fn_40cff0(g_00a5c66a << 4)) * 50) >> 14;
            z += ((fn_40cff0(g_00a5c66a << 4) + fn_40d010(g_00a5c66a << 4)) * 50) >> 14;
            y -= 100;
        } else {
            y += 100;
        }
        rem = timer;
        a = (x * (20 - rem) + actor->x * rem) / 20;
        ny = (y * (20 - rem) + actor->y * rem) / 20;
        nz = (z * (20 - rem) + actor->z * rem) / 20;
        s->x += (a - s->x) >> 1;
        s->y += (ny - s->y) >> 1;
        s->z += (nz - s->z) >> 1;
    }
    return 1;
}
