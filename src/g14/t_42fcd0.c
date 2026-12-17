/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042fcd0..0x0042fe8f (443 B code / 448 B span, TU 14).
 * - __fastcall(ecx=self, edx=query). The scan is written once as an inline
 *   helper and instantiated twice: self->flags bit 16 selects the animation
 *   mask/compare pair and which shape field to test. On a match it stamps
 *   state, notifies helpers, finds the hit target and repaints the hit.
 * - Returns 1 on a hit, otherwise the sticky `found` flag.
 * - Compiler: MSVC 5.0 SP3 /nologo /Gr /O2 /c.
 */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct AnimEntry {
    int flags;
    u8 pad[0x20];
} AnimEntry;

typedef struct Actor {
    u8 pad0[0x248];
    u32 flags;
    u8 pad1[0x2b6 - 0x24c];
    unsigned short field2b6;
    u8 pad2[0x2bc - 0x2b8];
    short field2bc;
    u8 pad3[0x2ed - 0x2be];
    u8 field2ed;
    u8 pad4[0x2fa - 0x2ee];
    u8 field2fa;
} Actor;

typedef struct AnimQuery {
    u8 pad0[0xc];
    int field0c;
    u8 pad1[0x2c - 0x10];
    u8 flags;
    u8 count;
    u8 pad2[0x32 - 0x2e];
    unsigned short ids[1];
} AnimQuery;

typedef struct ShapeInfo {
    int pad0[2];
    unsigned short idA;
    unsigned short idB;
    int pad1;
} ShapeInfo;

typedef struct HitPart {
    u8 pad0[0xc];
    unsigned short count;
} HitPart;

typedef struct HitTarget {
    u8 pad0[0x3c];
    HitPart *part;
    u8 pad1[0x46 - 0x40];
    u8 type;
} HitTarget;

extern AnimEntry *g_00a2fa00;
extern u8 *__fastcall fn_445950(unsigned short key);
extern void __fastcall fn_43b0f0(unsigned short id, ShapeInfo *info);
extern void __fastcall fn_430580(Actor *self);
extern void __fastcall fn_430790(Actor *self, int a, int b, int c, void *p);
extern HitTarget *__fastcall fn_433a50(Actor *self, unsigned char val, int lo, int hi);
extern void __fastcall fn_424b60(Actor *self, int a, int color, int n);

static __inline int paint(Actor *self, AnimQuery *q)
{
    HitTarget *hit;

    self->field2ed = 0x14;
    fn_430580(self);
    fn_430790(self, 0, 0, 0x24, &q->field0c);
    hit = fn_433a50(self, self->field2fa, -0x8000, -0x6100);
    if (hit) {
        if (hit->type != 1) {
            if (hit->part) {
                if (hit->part->count) {
                    fn_424b60(self, 0x1f, 0x808080, hit->type - 1);
                }
            }
        }
    }
    return 1;
}

int __fastcall t_42fcd0(Actor *self, AnimQuery *q)
{
    ShapeInfo info;
    int found = 0;
    int i;
    int id;

    if ((self->flags & 1) && (q->flags & 1)) {
        if (self->flags & 0x10000) {
            for (i = 0; i < (unsigned char)q->count; i++) {
                id = q->ids[i];
                if ((g_00a2fa00[id].flags & 0x18001000) == 0x08001000) {
                    if (fn_445950((unsigned short)id) == 0) {
                        found = 1;
                        if ((int)self->field2bc == id) {
                            fn_43b0f0((unsigned short)id, &info);
                            if (self->field2b6 == info.idB)
                                return paint(self, q);
                        }
                    }
                }
            }
        } else {
            for (i = 0; i < (unsigned char)q->count; i++) {
                id = q->ids[i];
                if ((g_00a2fa00[id].flags & 0xc0004000) == 0x40004000) {
                    if (fn_445950((unsigned short)id) == 0) {
                        found = 1;
                        if ((int)self->field2bc == id) {
                            fn_43b0f0((unsigned short)id, &info);
                            if (self->field2b6 == info.idA)
                                return paint(self, q);
                        }
                    }
                }
            }
        }
    }
    return found;
}
