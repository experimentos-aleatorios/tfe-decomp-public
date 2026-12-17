/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00449170..0x0044940b (667 B code / 672 B span, TU 24, GAME)
 * Function: t_449170 (__fastcall, ecx=this)
 * Semantics: register Thing p in g_00a30c00[kind][4] slot table; if no free
 * slot, evict the occupant farthest from the camera; then install p and
 * refresh its cached animation fields.
 */
#include <stddef.h>

typedef union ThingTab {
    int slots[48];                     /* 0x30 .. 0xF0 */
    struct {
        unsigned char pad10[0x10];
        unsigned short src40;          /* 0x40 */
        unsigned short src42;          /* 0x42 */
        unsigned short src44;          /* 0x44 */
    } hdr;
} ThingTab;

typedef struct Thing {
    unsigned char pad000[0x20];
    struct Thing *link;                /* 0x20 */
    void *info;                        /* 0x24 */
    unsigned char pad028[0x08];
    ThingTab tab;                      /* 0x30 */
    short fieldF0[124];                /* 0xF0 */
    int field1E8;                      /* 0x1E8 */
    unsigned char pad1EC[0x0C];
    int field1F8;                      /* 0x1F8 */
    int field1FC;                      /* 0x1FC */
    int field200;                      /* 0x200 */
    int field204;                      /* 0x204 */
    int field208;                      /* 0x208 */
    unsigned char pad20C[0x04];
    unsigned short dst210;             /* 0x210 */
    unsigned short dst212;             /* 0x212 */
    unsigned short dst214;             /* 0x214 */
    unsigned char pad216[0x32];
    unsigned int flags248;             /* 0x248 */
    unsigned char pad24C[0x04];
    unsigned int flags250;             /* 0x250 */
    unsigned char pad254[0x9E];
    unsigned char kind;                /* 0x2F2 */
    unsigned char pad2F3[0x05];
    unsigned char field2F8;            /* 0x2F8 */
    unsigned char pad2F9[0x07];
    unsigned char field300;            /* 0x300 */
    unsigned char field301;            /* 0x301 */
} Thing;

typedef struct Slot {
    void *ptr;
    Thing *next;
} Slot;

extern Slot g_00a30c00[256][4];
extern unsigned char g_00a362e2[];
extern short g_00a5c660;
extern short g_00a5c662;
extern short g_00a5c664;

extern void __fastcall fn_410d20(Thing *p);
extern void __fastcall fn_449000(Thing *self);
extern void __fastcall fn_449090(Thing *p);
extern void __fastcall fn_44bde0(Thing *p);

int __fastcall t_449170(Thing *p)
{
    Slot *base;
    Slot *s;
    Slot *chosen;
    int i;
    int count;
    int maxDist;
    Slot *best;

    for (i = 0, s = g_00a30c00[p->kind]; i < 4; i++, s++)
        if (s->ptr != 0 && s->next == p)
            return 1;

    for (i = 0, s = g_00a30c00[p->kind]; i < 4; i++, s++) {
        chosen = s;
        if (s->ptr != 0 && s->next == 0)
            goto install;
    }

    maxDist = 0;
    s = g_00a30c00[p->kind];
    for (i = 4; i != 0; i--) {
        if (s->ptr != 0 && s->next != 0 && (s->next->flags250 & 0x02000000) == 0) {
            Thing *t = s->next;
            int dx = (t->field200 >> 8) - g_00a5c660;
            int dy = (t->field204 >> 4) - g_00a5c662;
            int dz = (t->field208 >> 8) + g_00a5c664;
            int dist = dx * dx + dy * dy + dz * dz;
            if (dist >= maxDist) {
                maxDist = dist;
                best = s;
            }
        }
        s++;
    }

    if (maxDist == 0)
        return 0;
    chosen = best;

    {
        Thing *occ = chosen->next;
        if (p->flags250 & 0x02000000) {
            occ->flags248 &= ~0x00040000u;
            if ((occ->flags248 & 0x20000000u) == 0) {
                fn_410d20(occ);
                fn_449090(occ);
                fn_44bde0(occ);
            }
        } else {
            int dx = (p->field200 >> 8) - g_00a5c660;
            int dy = (p->field204 >> 4) - g_00a5c662;
            int dz = (p->field208 >> 8) + g_00a5c664;
            int dist = dx * dx + dy * dy + dz * dz;
            if (dist < maxDist) {
                occ->flags248 &= ~0x00040000u;
                if ((occ->flags248 & 0x20000000u) == 0) {
                    fn_410d20(occ);
                    fn_449090(occ);
                    fn_44bde0(occ);
                }
            } else
                return 0;
        }
    }

install:
    chosen->next = p;
    p->link = chosen->ptr;
    p->link->tab.hdr.src40 = p->dst210;
    p->link->tab.hdr.src42 = p->dst212;
    p->link->tab.hdr.src44 = p->dst214;
    fn_449000(p);

    if (p->field1F8 != 0) {
        int idx = p->field301;
        short f;
        p->field1F8 = p->tab.slots[idx];
        f = p->fieldF0[idx] & 0x1F00;
        if (f != 0)
            p->field1F8 = 0;
    }
    if (p->field1FC != 0) {
        int idx = p->field300;
        short f;
        p->field1FC = p->tab.slots[idx];
        f = p->fieldF0[idx] & 0x1F00;
        if (f != 0)
            p->field1FC = 0;
    }
    if (p->field1E8 == 0)
        p->field2F8 = g_00a362e2[(unsigned int)p->kind * 16];
    p->field1E8 = p->tab.slots[p->field2F8];
    return 1;
}
