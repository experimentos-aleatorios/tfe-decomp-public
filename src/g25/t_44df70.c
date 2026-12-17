/*
 * probes/r_44df70/READABLE.c -- Clean C reconstruction of 0x0044df70
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044df70..0x0044dfc0 (75 B code / 80 B span, 5 B nop pad).
 * - Region/TU: GAME / TU 25. Direct callers: 2. Callee: 0x0044df00 (fn_44df00).
 * - Calling convention: __fastcall, single argument ECX -> "self" (the mov %ecx,%ebp
 *   prologue confirms one register parameter, no stack args; ret with no imm16).
 * - Semantics: Early-out if the FLAG_2000 gate bit is set in the object's +0x250
 *   status word. Otherwise walk the 48-entry slot pointer array at +0x30 and, for
 *   every slot that is allocated (non-null), has a non-null subobject at +0x38
 *   carrying flag 0x02 at subobject+0x05, and has a non-null object at +0x3C,
 *   invoke fn_44df00(self->field_20, slot, &slot->field_18) -- i.e. hand the
 *   owning context, the slot, and a pointer to the slot's +0x18 payload to the
 *   per-slot update routine.
 * - Field naming: offsets are literal (+0x18, +0x38, +0x3C, +0x250). The +0x250
 *   test is `test $0x20,%ah` on a dword load, i.e. bit 13 == 0x2000, not 0x20.
 * - Layout note: Slot's pad19 must be 0x1F bytes so field_38 lands exactly at
 *   +0x38 (0x18 + 1 + 0x1F = 0x38); a 0x20 pad would misplace it at +0x39.
 * - Compiler: MSVC 5.0 SP3 CL.EXE 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 *   /O2 strength-reduces the count-up loop into the esi/bx/edi pointer-walk +
 *   dec/jne form seen in the disassembly from the readable for(i = 0; i < 48; i++)
 *   source below, so no artificial pointer arithmetic is needed.
 * - Verification: screen.py RESULT: PASS, built=80 target_span=80, differing=0,
 *   relocs=1 (the single call to fn_44df00); lawcheck --strict-code CLEAN
 *   (volatile=0 asm=0 register_asm=0 _g_0=0 byte_blob=0); verify.py --plant
 *   PLANT OK.
 */

typedef struct SlotSub {
    unsigned char pad0[5];
    unsigned char flags; /* +0x05 */
} SlotSub;

typedef struct Slot {
    unsigned char pad0[0x18];
    unsigned char field_18; /* +0x18 */
    unsigned char pad19[0x1F];
    SlotSub *field_38; /* +0x38 */
    void *field_3C;    /* +0x3C */
} Slot;

typedef struct Obj44df70 {
    unsigned char pad0[0x20];
    void *field_20;        /* +0x20 */
    unsigned char pad24[0x0C];
    Slot *slots[48];       /* +0x30 */
    unsigned char padF0[0x160];
    unsigned int flags250; /* +0x250 */
} Obj44df70;

#define FLAG_2000 0x2000u
#define SLOT_FLAG_ACTIVE 0x02

extern void __fastcall fn_44df00(void *a, Slot *s, unsigned char *p);

void __fastcall t_44df70(Obj44df70 *self)
{
    int i;

    if (self->flags250 & FLAG_2000)
        return;

    for (i = 0; i < 48; i++) {
        Slot *s = self->slots[i];
        if (s != 0 && s->field_38 != 0 && (s->field_38->flags & SLOT_FLAG_ACTIVE) != 0 &&
            s->field_3C != 0) {
            fn_44df00(self->field_20, s, &s->field_18);
        }
    }
}
