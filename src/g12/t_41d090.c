#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/* PORT NOTES: r_41d090 (t_41d090) - grid cell walk that validates entries and
   then clears the 0x20 "visited" flags in two passes.
   __fastcall(e, out, a, b, c): e arrives in ecx, out in edx, three stack args
   (ret 0xc).  Ids are unsigned ints compared against the 0xffff sentinel. */

typedef struct Ent {
    short x;
    short y;
    short z;
} Ent;

typedef struct AnimInfo {
    unsigned int field0;       /* +0x00: 0x30 / 0x20 flag bits */
    unsigned char pad04[0x20]; /* rest of the 0x24-byte record */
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
extern unsigned short *g_00a35f98;
extern int g_00a5c220;
extern int g_00a5c204;

extern short __fastcall fn_41d530(unsigned int id, int x, int z, int y,
                                  int a, int b, int c);
extern void __fastcall fn_43b0f0(short id, AnimOut *out);

int __fastcall t_41d090(Ent *e, AnimOut *out, int a, int b, int c)
{
    unsigned short *grid = g_00a35f98 + 2;
    int x = e->x;
    int idx = x / 512 + e->z / 512 * 512 / 8;
    int z = e->z;
    unsigned short *p;
    unsigned short *listStart;
    unsigned int id;

    g_00a5c220 = 0;
    g_00a5c204 = 0;
    p = (unsigned short *)((unsigned char *)grid + grid[idx]);
    listStart = p;

    id = *p++;
    while (id != 0xffff) {
        if ((g_00a2fa00[id].field0 & 0x30) == 0) {
            if (fn_41d530(id, x, z, e->y, a, b, c) != 0) {
                fn_43b0f0(id, out);
                p = listStart;
                id = *p++;
                while (id != 0xffff) {
                    g_00a2fa00[id].field0 &= ~0x20u;
                    id = *p++;
                }
                return 1;
            }
            g_00a2fa00[id].field0 |= 0x20u;
        }
        id = *p++;
    }

    p = listStart;
    id = *p++;
    while (id != 0xffff) {
        g_00a2fa00[id].field0 &= ~0x20u;
        id = *p++;
    }
    return 0;
}
