/*
 * probes/r_44c320/READABLE.c -- Clean C reconstruction of PC.EXE 0x0044c320 (214 B code / 224 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044c320..0x0044c3f5 (214 B of code; 224 B span with tail nops).
 * - Semantics: per-object event handler. The event type byte lives at obj+0x2f2.
 *   Type 0x18 raises the 16-bit counter at state+0x48 by 30, type 0x19 raises the
 *   counter at state+0x46 by 30, type 0x1a raises the counter at state+0x44 by 30;
 *   every counter is clamped to 990 (0x3de). Types 0x18/0x19 additionally raise
 *   flag bits 0/1 of state+0x14 and, the first time each flag is seen unset, store
 *   30 into the byte globals g_00a69009 / g_00a6900a; type 0x1a raises flag bit 2.
 *   Return value: 1 / 2 / 3 for the three handled types, 0 for any other type.
 * - Inputs: first argument unused; second argument is the object whose +0x2f2
 *   byte selects the event type.
 * - Globals: g_004b5c58 (pointer to the shared state block), g_00a69009 and
 *   g_00a6900a (one-shot event counters, byte sized).
 * - Structs: Obj44C320 = object view (event type byte at +0x2f2);
 *   G4B5C58 = state block (flag byte at +0x14, counters at +0x44/+0x46/+0x48).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 224/224 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct Obj44C320 {
    unsigned char pad[0x2f2];
    unsigned char type; /* +0x2f2 event type */
} Obj44C320;

typedef struct G4B5C58 {
    unsigned char pad0[0x14];
    unsigned char flags; /* +0x14 event flags (bit 0, 1, 2) */
    unsigned char pad15[0x2f];
    short f44; /* +0x44 counter raised by type 0x1a */
    short f46; /* +0x46 counter raised by type 0x19 */
    short f48; /* +0x48 counter raised by type 0x18 */
} G4B5C58;

extern G4B5C58 *g_004b5c58;
extern unsigned char g_00a69009;
extern unsigned char g_00a6900a;

int __fastcall t_44c320(void *unused, Obj44C320 *obj)
{
    unsigned char type;

    type = obj->type;

    if (type == 0x18) {
        if (!(g_004b5c58->flags & 1)) {
            g_00a69009 = 30;
        }
        g_004b5c58->flags |= 1;
        g_004b5c58->f48 += 30;
        if (g_004b5c58->f48 > 0x3de) {
            g_004b5c58->f48 = 0x3de;
        }
        return 1;
    }

    if (type == 0x19) {
        if (!(g_004b5c58->flags & 2)) {
            g_00a6900a = 30;
        }
        g_004b5c58->flags |= 2;
        g_004b5c58->f46 += 30;
        if (g_004b5c58->f46 > 0x3de) {
            g_004b5c58->f46 = 0x3de;
        }
        return 2;
    }

    if (type == 0x1a) {
        g_004b5c58->flags |= 4;
        g_004b5c58->f44 += 30;
        if (g_004b5c58->f44 > 0x3de) {
            g_004b5c58->f44 = 0x3de;
        }
        return 3;
    }

    return 0;
}
