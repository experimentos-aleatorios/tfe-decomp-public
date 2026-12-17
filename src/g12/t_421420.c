/*
 * probes/r_421420/READABLE.c -- Clean C reconstruction of PC.EXE 0x00421420
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00421420 (401 B of code; the 416 B span also holds the
 *   MSVC switch tables that the compiler emitted right after the function:
 *   a 5-entry jump table at +0x15C and a 33-byte case-range table at +0x170).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Semantics: per-entity "may this entity still act?" gate.
 *   Returns 1 when the entity is allowed to continue, 0 when it must stop.
 *   Inputs: the entity (ecx) and a range/level parameter (edx).
 *   Entity layout used here: status word at +0x250, attribute byte at +0x294,
 *   kind byte at +0x2F2, state byte at +0x305.
 *   Status bits: 0x40000 = primary/active path, 0x20000 = secondary path.
 *   Flow:
 *     - neither status bit set                     -> stop (0)
 *     - parameter below 0x190                      -> clear both status bits,
 *                                                     stop (0)
 *     - state byte == 0x16 and attribute bit 0x10 clear -> keep going (1)
 *     - primary bit set:
 *         * fn_420510 says "not busy": pick the kind-specific branch
 *           (kinds 4/12/32/36 compare a counter ratio against the 0xFF
 *           budget and may re-arm through fn_420ee0), then honour the
 *           secondary bit (0x20 budget -> fn_4206a0) and finish with
 *           fn_420630.
 *         * otherwise ask fn_421790; on success finish with fn_420cf0,
 *           else with fn_420630.
 *     - secondary bit only: a 0x40 budget that runs out triggers fn_4206a0.
 * - Globals: none. Callees are the auto-resolved fn_<6hex> externs listed
 *   below (no IAT imports, no string literals).
 * - Verification: 401/401 B code, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Ent {
    unsigned char pad000[0x250];
    int status;                 /* +0x250: 0x40000 primary, 0x20000 secondary */
    unsigned char pad254[0x294 - 0x254];
    unsigned char attr_flags;   /* +0x294: bit 0x10 blocks the plain allow path */
    unsigned char pad295[0x2f2 - 0x295];
    unsigned char kind;         /* +0x2F2: switch selector (4/12/32/36) */
    unsigned char pad2f3[0x305 - 0x2f3];
    unsigned char state;        /* +0x305: 0x16 means "already settled" */
} Ent;

extern int __fastcall fn_4201e0(int amount);
extern int __fastcall fn_420510(Ent *e);
extern void __fastcall fn_420630(Ent *e);
extern void __fastcall fn_4206a0(Ent *e);
extern void __fastcall fn_420cf0(Ent *e);
extern int __fastcall fn_420ee0(Ent *e, int param);
extern unsigned char __fastcall fn_4212c0(Ent *e);
extern int __fastcall fn_4213d0(Ent *e);
extern int __fastcall fn_421790(Ent *e);

int __fastcall t_421420(Ent *e, int param)
{
    int status = e->status;

    /* Neither status bit is set: the entity is inert. */
    if ((status & 0x40000) == 0 && (status & 0x20000) == 0)
        return 0;

    /* Out of range: drop both status bits and stop. */
    if (param < 0x190) {
        e->status = status & ~0x60000;
        return 0;
    }

    /* Settled state with no blocking attribute: allow the action. */
    if (e->state == 0x16 && (e->attr_flags & 0x10) == 0)
        return 1;

    if (status & 0x40000) {
        if (fn_420510(e) == 0) {
            switch (e->kind) {
            case 4:
            case 12:
            case 32:
            case 36:
                /* Re-arm only while the 0xFF budget outlasts the ratio. */
                if (fn_4201e0(0xff) <
                    (unsigned char)fn_4212c0(e) / fn_4213d0(e)) {
                    if (fn_420ee0(e, param) != 0)
                        return 1;
                }
                break;
            }
            if ((e->status & 0x20000) != 0) {
                if (fn_4201e0(0x20) == 0) {
                    fn_4206a0(e);
                    return 1;
                }
            }
            fn_420630(e);
            return 1;
        }
        if (fn_421790(e) != 0) {
            fn_420cf0(e);
            return 1;
        }
        fn_420630(e);
        return 1;
    }

    /* Secondary path only. */
    if (status & 0x20000) {
        if (fn_4201e0(0x40) == 0) {
            fn_4206a0(e);
            return 1;
        }
    }
    return 0;
}
