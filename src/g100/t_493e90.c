/*
 * probes/r_493e90/READABLE.c -- Clean C reconstruction of PC.EXE 0x00493e90
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493e90..0x00493f22 (147 B code / 160 B span), TU 100 (GAME).
 * - Semantics: per-frame update of an object that owns a list of sub-objects.
 *   +0xAC  : alternate-path flag; when set the whole update is delegated to
 *             fn_46d2b0 and the sub-object loop is skipped entirely.
 *   +0xEC  : number of live sub-objects; their pointers live in the array at +0xF0.
 *   +0xDC  : mode flag; when clear, every sub-object has both of its slots
 *             processed (slot +0x14 with tag 0, then slot +0x18 with tag 1).
 *   +0x134 : when set, only slot +0x18 (tag 1) is processed.
 *   +0x13C : when set (and +0x134 clear), only slot +0x14 (tag 0) is processed.
 *   +0xC0  : when set, fn_493ff0 (post-pass) runs before fn_494020 (finish),
 *             which always runs.
 * - fn_493f30(self, slot_value, tag): __fastcall -- self in ECX, slot value in
 *   EDX, tag on the stack.
 * - Globals: none; all state lives inside the object pointed to by `self`.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 147/147 B of code, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct SubObj {
    unsigned char pad00[0x14];
    void *slot_14;              /* 0x14 */
    void *slot_18;              /* 0x18 */
} SubObj;

typedef struct Obj493e90 {
    unsigned char pad00[0xac];
    int flag_ac;                /* 0xAC: delegate to the alternate update path */
    unsigned char padb0[0x10];
    int flag_c0;                /* 0xC0: run the post-pass */
    unsigned char padc4[0x18];
    int flag_dc;                /* 0xDC: slot-processing mode */
    unsigned char pade0[0x0c];
    int count;                  /* 0xEC: number of live sub-objects */
    SubObj *subs[17];           /* 0xF0: sub-object pointer array */
    int flag_134;               /* 0x134: slot +0x18 only */
    unsigned char pad138[4];
    int flag_13c;               /* 0x13C: slot +0x14 only */
} Obj493e90;

extern void __fastcall fn_46d2b0(Obj493e90 *self);
extern void __fastcall fn_493f30(Obj493e90 *self, void *slot_value, int tag);
extern void __fastcall fn_493ff0(Obj493e90 *self);
extern void __fastcall fn_494020(Obj493e90 *self);

void __fastcall t_493e90(Obj493e90 *self)
{
    int i;
    int count;
    SubObj **p;
    SubObj *sub;

    if (self->flag_ac != 0) {
        fn_46d2b0(self);
    } else {
        count = self->count;
        i = 0;
        if (count > 0) {
            p = &self->subs[0];
            do {
                sub = *p;
                if (self->flag_dc != 0) {
                    if (self->flag_134 != 0) {
                        fn_493f30(self, sub->slot_18, 1);
                    } else if (self->flag_13c == 0) {
                        fn_493f30(self, sub->slot_14, 0);
                    }
                } else {
                    fn_493f30(self, sub->slot_14, 0);
                    fn_493f30(self, sub->slot_18, 1);
                }
                count = self->count;
                i++;
                p++;
            } while (i < count);
        }
    }

    if (self->flag_c0 != 0) {
        fn_493ff0(self);
    }
    fn_494020(self);
}
