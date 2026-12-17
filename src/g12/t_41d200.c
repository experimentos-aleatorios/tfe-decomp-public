/*
 * PORT NOTES: target 0x0041d200 (TU 12, GAME)
 * __fastcall: ecx = self, edx = ref, 4 stack args (obj, a, b, c), ret 0x10.
 * Marks the anim entries of the grid cell around `obj`, clears the marks,
 * then walks every active projectile record, tests its grid cell and keeps
 * the closest hit.  Returns 0 with no active projectile, 2 when a closer
 * candidate was found, otherwise 1.
 */
#include <windows.h>

typedef struct Ent {
    short x;
    short y;
    short z;
} Ent;

typedef struct Proj {
    short v0;
    short p2;
    short v4;
    short p6;
} Proj;

typedef struct AnimInfo {
    unsigned int field0;       /* +0x00: 0x30 / 0x20 flag bits */
    unsigned char pad04[0x20]; /* rest of the 0x24-byte record */
} AnimInfo;

extern AnimInfo *g_00a2fa00;
extern unsigned short *g_00a35f98;
extern Proj *g_00a5c200;
extern int g_00a5c204;
extern int g_00a5c220;
extern int g_00a5c008[];

extern short __fastcall fn_41d530(unsigned int id, int x, int z, int y,
                                  int a, int b, int c);
extern int __fastcall fn_41ec90(Ent *self, int camX, int nearX, int camY);

int __fastcall t_41d200(Ent *self, Ent *ref, Ent *obj, int a, int b, int c)
{
    int dz, dy, dx;
    unsigned short *grid;
    unsigned short *p;
    unsigned short *list;
    unsigned id;
    int idx;
    int i;
    int best;
    int saved;
    Proj *pp;

    dx = ref->x - obj->x;
    dy = ref->y - obj->y;
    dz = ref->z - obj->z;
    grid = g_00a35f98 + 2;

    g_00a5c200 = (Proj *)obj;
    g_00a5c220 = 0;
    g_00a5c204 = 1;

    idx = dx / 512 + (dz / 512 << 9) / 8;
    p = (unsigned short *)((unsigned char *)grid + grid[idx]);
    list = p;

    id = *p++;
    while (id != 0xffff) {
        if ((g_00a2fa00[id].field0 & 0x30) == 0) {
            fn_41d530(id, dx, dz, dy, a, b, c);
            g_00a2fa00[id].field0 |= 0x20u;
        }
        id = *p++;
    }

    p = list;
    id = *p++;
    while (id != 0xffff) {
        g_00a2fa00[id].field0 &= ~0x20u;
        id = *p++;
    }

    saved = g_00a5c220;
    fn_41ec90(self, dx, -dy, dz);
    if (g_00a5c220 != 0) {

    g_00a5c204 = 0;
    best = -1;
    i = 0;
    pp = g_00a5c200;
    pp->v4 = 0;
    pp = g_00a5c200;
    pp->v0 = g_00a5c204;

    for (; i < g_00a5c220; i++) {
        int *rec = &g_00a5c008[i * 4];
        dx = ref->x - rec[-2];
        dz = ref->z - rec[0];
        idx = dx / 512 + (dz / 512 << 9) / 8;
        p = (unsigned short *)((unsigned char *)grid + grid[idx]);
        list = p;

        id = *p++;
        while (id != 0xffff) {
            if ((g_00a2fa00[id].field0 & 0x30) == 0) {
                g_00a2fa00[id].field0 |= 0x20u;
                if (fn_41d530(id, dx, dz, dy, a, b, c) != 0)
                    goto next;
            }
            id = *p++;
        }
        if (fn_41ec90(self, dx, -dy, dz) == 0) {
            g_00a5c200->v0 = (short)rec[-2];
            g_00a5c200->v4 = (short)rec[0];
            best = i;
        }
    next:
        p = list;
        id = *p++;
        while (id != 0xffff) {
            g_00a2fa00[id].field0 &= ~0x20u;
            id = *p++;
        }
    }

    if (saved == 0 || best >= saved)
        return 1;
    return 2;
    }
    return 0;
}
