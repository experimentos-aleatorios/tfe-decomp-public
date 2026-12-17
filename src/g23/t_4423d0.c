#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/* PORT NOTES: 0x004423d0; clears/sets entry bit 0 by mask, zeroes f14/f18, fallback bit. MSVC 5.0 SP3 /Gr /O2. */
typedef struct Entry {
    unsigned int f0;
    unsigned int flags;
    unsigned int f8;
    unsigned int fC;
    unsigned int f10;
    unsigned int f14;
    unsigned int f18;
} Entry;
typedef struct Container {
    Entry *items;
    unsigned char count;
    unsigned char pad5[2];
    unsigned char field7;
} Container;
extern int g_004c6538;
extern int g_00a2d860;
extern int g_004c64a8;
void __fastcall t_4423d0(Container *self, unsigned int mask)
{
    int count;
    Entry *items;
    int activated;
    int i;
    count = (int)self->count;
    items = self->items;
    activated = 0;
    if (items != 0) {
        g_00a2d860 = g_004c6538;
        i = 0;
        if (count > 0) {
            Entry *p = items;
            do {
                p->flags &= ~1u;
                if (p->flags & mask) {
                    p->flags |= 1u;
                    activated = 1;
                    self->field7 = (unsigned char)i;
                }
                i++;
                p->f14 = 0;
                p->f18 = 0;
                p++;
            } while (i < count);
        }
        if (activated == 0) {
            if (g_004c64a8 != 7 && g_004c64a8 != 8) {
                Entry *a = self->items;
                int idx = (int)self->field7;
                a[idx].flags |= 1;
            }
        }
    }
}
