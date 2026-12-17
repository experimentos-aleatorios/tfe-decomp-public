/*
 * probes/r_493950/READABLE.c -- Clean C reconstruction of 0x00493950 (94 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493950..0x004939b0 (TU 100, GAME).
 * - Semantics: Allocates an 0x18-byte vtable-like object via the owner's vtable
 *   allocator (this, arg=1, size=0x18), stores it at this+0x154, then fills six
 *   function-pointer slots (offsets 0x00..0x14) with fixed handlers.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct VObj {
    void *slot0;  /* 0x00 */
    void *slot4;  /* 0x04 */
    void *slot8;  /* 0x08 */
    void *slotC;  /* 0x0C */
    void *slot10; /* 0x10 */
    void *slot14; /* 0x14 */
} VObj;

typedef struct OwnerVt {
    void *(__fastcall *alloc)(void *self, int arg, int size); /* 0x00 */
} OwnerVt;

typedef struct Owner {
    char pad0[4];
    OwnerVt *vt; /* 0x04 */
    char pad8[0x14c];
    VObj *obj; /* 0x154 */
} Owner;

extern void fn_4939b0(void);
extern void fn_493a90(void);
extern void fn_493c30(void);
extern void fn_493e90(void);
extern void fn_4940f0(void);
extern void fn_494100(void);

void __fastcall t_493950(Owner *self)
{
    void *(__fastcall *alloc)(void *self, int arg, int size);

    alloc = self->vt->alloc;
    self->obj = (VObj *)alloc(self, 1, 0x18);
    self->obj->slot0 = (void *)fn_4939b0;
    self->obj->slot4 = (void *)fn_493a90;
    self->obj->slot8 = (void *)fn_493c30;
    self->obj->slotC = (void *)fn_493e90;
    self->obj->slot10 = (void *)fn_4940f0;
    self->obj->slot14 = (void *)fn_494100;
}
