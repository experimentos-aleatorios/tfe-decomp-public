/* PORT NOTES: selector scan over 6 animation slots; clears a flag bit in a
 * 28-byte slot table and submits a draw record for the matching item. */
/* peek: comment-only edit keeps code identical */
#include <stddef.h>

typedef struct AnimInfo {
    unsigned int field0;
    unsigned int field4;
    unsigned char rest[28];
} AnimInfo;

typedef struct DrawRecord {
    unsigned char header[0x0c];
    unsigned short u0;
    unsigned short v0;
    unsigned short x1;
    unsigned short y1;
    unsigned char gap14[6];
    unsigned short y2;
    unsigned short u2;
    unsigned char gap1e[14];
    unsigned char flags;
    unsigned char count;
    unsigned char aux0;
    unsigned char aux1;
    unsigned char marker;
    unsigned char pad31;
    unsigned short points[1];
} DrawRecord;

typedef struct Item {
    unsigned char pad00[0x1e];
    unsigned short tag;      /* 0x1e */
    unsigned char pad20[0x12];
    unsigned short index;    /* 0x32 */
} Item;

extern short g_004c6558;
extern AnimInfo *g_00a2fa00;
extern unsigned char *g_00a31f90;
extern unsigned short g_00a2fac4[];
extern unsigned short g_00a2fae8[];

extern Item *__fastcall fn_414980(unsigned short key);
extern void __fastcall fn_414ad0(DrawRecord *src, DrawRecord *dst);
extern void __fastcall fn_415290(void *obj, unsigned int flags);

void __fastcall t_414d40(Item *ent, unsigned int argb, unsigned int argc)
{
    int n;
    int i;
    int j;
    int found;

    for (n = 0; n < 6; n++) {
        j = 0;
        found = 1;
        for (i = 0; i < 16; i += 2) {
            unsigned short tag = ent->tag;
            if (tag != 0 && tag == g_00a2fae8[n * 8 + j]) {
                found = 0;
                if (argc) {
                    g_00a2fac4[n] &= (unsigned short)~(1u << i);
                }
                g_00a2fac4[n] ^= (unsigned short)(1u << ((unsigned short)argc + i));
                if (g_00a2fac4[n] != g_00a2fac4[n + 6]) {
                    goto next_selector;
                }
            }
            j++;
        }
        if (found == 0) {
            Item *item = fn_414980(g_00a2fac4[n + 12]);
            if (item != NULL) {
                fn_414ad0((DrawRecord *)ent, (DrawRecord *)item);
                fn_415290(item, argb | 4u);
                if (g_004c6558 == 4 && item->tag == 0xa7) {
                    unsigned int value;
                    unsigned int slot;
                    unsigned char *fp;
                    fp = g_00a31f90;
                    value = g_00a2fa00[item->index].field4;
                    slot = (value >> 4) & 0x3f;
                    ((short *)fp)[slot * 14 + 8] &= ~1;
                }
            }
        }
    next_selector: ;
    }
}
