/*
 * probes/r_42d1e0/cand.c -- Clean C reconstruction of 0x0042d1e0 (114 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042d1e0..0x0042d252 (TU 14, GAME).
 * - Semantics: Calls helper 0x42d150 on this, then walks a child object at *(this)
 *   and conditionally calls 0x42d150 on up to 5 sub-slots (+8,+c,+10,+14,+18),
 *   guarded by byte flag at +5 (bit 0x10 early-out/set, bit 0x80 selects +14-only path).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj42D1E0 {
    unsigned char pad0[5];
    unsigned char flags;       /* +0x05 */
    unsigned char pad6[2];
    struct Obj42D1E0 *slot8;   /* +0x08 */
    struct Obj42D1E0 *slotC;   /* +0x0C */
    struct Obj42D1E0 *slot10;  /* +0x10 */
    struct Obj42D1E0 *slot14;  /* +0x14 */
    struct Obj42D1E0 *slot18;  /* +0x18 */
} Obj42D1E0;

typedef struct Ctx42D1E0 {
    Obj42D1E0 *obj; /* +0x00 */
} Ctx42D1E0;

extern void __fastcall fn_42d150(void *p);

void __fastcall t_42d1e0(Ctx42D1E0 *self)
{
    Obj42D1E0 *obj;
    unsigned char flags;

    fn_42d150(self);
    obj = self->obj;
    flags = obj->flags;
    if (flags & 0x10) {
        return;
    }
    obj->flags = flags | 0x10;

    if (obj->slot8) {
        fn_42d150(&obj->slot8);
    }
    if (obj->slotC) {
        fn_42d150(&obj->slotC);
    }
    if (obj->slot10) {
        fn_42d150(&obj->slot10);
    }

    flags = obj->flags;
    if (flags & 0x80) {
        if (obj->slot14) {
            fn_42d150(&obj->slot14);
        }
        return;
    }

    if (obj->slot14) {
        fn_42d150(&obj->slot14);
    }
    if (obj->slot18) {
        fn_42d150(&obj->slot18);
    }
}
