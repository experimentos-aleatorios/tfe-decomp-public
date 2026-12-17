/*
 * probes/r_44c400/cand.c -- Clean C reconstruction of PC.EXE 0x0044c400
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044c400..0x0044c49d (157 B code / 160 B span, TU 24).
 * - Semantics: per-entity update tick.
 *     * No linked object (Entity.linked == NULL): clear bit 6 of Entity.flags_a
 *       (+0x248) and bit 28 of Entity.flags_b (+0x24c), then return.
 *     * Linked object present and bit 6 of flags_a set: when the linked object
 *       does not have state 0x10000000 in its +0x24 word, call fn_44d2b0 on the
 *       linked object, ask it for a value via fn_44c320 (published in
 *       g_00a68fc2) and hand that value to fn_44a250 when the mode byte at
 *       +0x2f2 is 0 or 1. Bit 28 of flags_b is then cleared.
 *     * Finally the quantized value at +0x20->+0x44 is recomputed as
 *       fn_44f870(Entity.value_2d0 >> 4, sub->quantized >> 4, 1) << 4.
 * - Inputs: Entity* (this) via __fastcall ECX.
 * - Outputs: mutates the entity, its sub-object and the global g_00a68fc2.
 * - Globals: g_00a68fc2 (short). Callees: fn_44d2b0, fn_44c320, fn_44a250,
 *   fn_44f870.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 160/160 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct LinkedObj {
    unsigned char pad0[0x24];
    unsigned int state24; /* +0x24 */
} LinkedObj;

typedef struct SubObj {
    unsigned char pad0[0x44];
    short quantized; /* +0x44 */
} SubObj;

typedef struct Entity {
    unsigned char pad0[0x14];
    LinkedObj *linked;   /* +0x14 */
    unsigned char pad18[0x8];
    SubObj *sub;        /* +0x20 */
    unsigned char pad24[0x224];
    unsigned int flags_a; /* +0x248 */
    unsigned int flags_b; /* +0x24c */
    unsigned char pad250[0x80];
    short value_2d0;      /* +0x2d0 */
    unsigned char pad2d2[0x20];
    unsigned char mode_2f2; /* +0x2f2 */
} Entity;

extern short g_00a68fc2;

extern void __fastcall fn_44d2b0(LinkedObj *obj);
extern short __fastcall fn_44c320(Entity *self, LinkedObj *obj);
extern void __fastcall fn_44a250(Entity *self, int value);
extern int __fastcall fn_44f870(int a, int b, int c);

void __fastcall t_44c400(Entity *self)
{
    if (self->linked == 0) {
        self->flags_a &= ~0x40u;
        self->flags_b &= ~0x10000000u;
        return;
    }

    if (self->flags_a & 0x40u) {
        if (!(self->linked->state24 & 0x10000000u)) {
            short value;
            unsigned char mode;

            fn_44d2b0(self->linked);
            value = fn_44c320(self, self->linked);
            g_00a68fc2 = value;

            mode = self->mode_2f2;
            if (mode == 0 || mode == 1) {
                fn_44a250(self, (int)value);
            }
        }
        self->flags_b &= ~0x10000000u;
    }

    self->sub->quantized =
        (short)(fn_44f870((int)self->value_2d0 >> 4,
                          (int)self->sub->quantized >> 4,
                          1) << 4);
}
