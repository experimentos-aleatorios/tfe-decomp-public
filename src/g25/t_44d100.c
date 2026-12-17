/*
 * probes/r_44d100/READABLE.c -- Clean C reconstruction of 0x0044d100 (421 B code, 432 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d100..0x0044d2a5 (TU 25, GAME). 421 B code + 11 B align padding.
 * - Compiler: MSVC 5.0 SP3 CL.EXE 11.00.7022, flags /nologo /Gr /O2 /c, run under wibo 1.2.0.
 * - Signature: `void __fastcall t_44d100(void)` -- no arguments, no return value.
 * - Semantics ("object input / AI tick pass", four phases):
 *     0) Early out: if the global mode word *g_004b5c58 has bit 0x202000 set, or the current
 *        object (g_004c6560) has any of 0x780000 in its flags248, the whole pass is skipped.
 *     1) Per-object gating loop over g_00a2d660[0 .. g_004c651c): an object is skipped when
 *        flags248 bit 0x20000000, flags250 bits 0x3020, or flags24c bit 0x20000000 is set, when
 *        either helper predicate (fn_4382b0 / fn_42f870) returns non-zero, or when flags248 has
 *        any of 0x12780000 (note: a superset of the earlier 0x780000 mask -> also covers the
 *        bit 0x1000000 case).
 *     2) Key/latch check: the two (current-key, previous-key) byte pairs at 0x305/0x306 and
 *        0x309/0x308 must agree (a zero current-key counts as "agree"). Objects failing this are
 *        skipped entirely.
 *     3) Dispatch decision for the surviving object:
 *        - flags24c bit 0x1000000 set      -> fn_432d70(obj, obj->field18).
 *        - else flags250 bit 0x200 set     -> fn_432d70 only if bit 0x4000 is clear.
 *        - else if key309 is not one of the pad faces {0x34,0x35,0x36,0x37}:
 *              fn_432d70 when (key305 != 0 && key309 != 0x51) || (flags250 & 0x40000),
 *              and always latch flags24c |= 0x800000 for this frame.
 *     4) Commit loop over the same object table: decrement the per-object byte countdown at
 *        0x2ed (if non-zero) and, for objects latched with 0x800000, call fn_420230(obj, id2f2).
 *     5) Finally decrement the current object's own 0x2ed countdown.
 * - Globals: g_004b5c58 (unsigned int *mode word), g_004c651c (object count),
 *            g_004c6560 (current object), g_00a2d660 (object pointer table).
 * - Struct: Obj44bc20 -- only the touched fields are named; pad bytes preserve exact offsets.
 * - Idioms proven here:
 *     * byte compare operand order encodes as `cmp mem,%dl` vs `cmp %dl,mem`: write the loaded
 *       value on the *left* (`o->key305 != o->prev306`) so the 0x306 memory operand lands in
 *       the r/m slot, matching target `3a 96 06 03 00 00`.
 *     * `testl $imm, mem` (f7 8x) appears for bit tests whose result is only compared to zero;
 *       `test $imm,reg` / `test %cl,%ch` high-byte forms fall out of 0x250 & 0x3020 / 0x200 /
 *       0x4000 masks on the cached flags word.
 *     * fn_420230 is called with the object in ecx (__fastcall) and the zero-extended byte
 *       0x2f2 in edx -> `unsigned char` field, passed as int.
 * - Verification: 432/432 B span, differing=0, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj44bc20 {
    unsigned char pad0[0x18];
    int field18;                 /* 0x18: handle / sub-object id passed to fn_432d70 */
    unsigned char pad1[0x22c];   /* 0x01c .. 0x247 */
    unsigned int flags248;       /* 0x248: state bitfield */
    unsigned int flags24c;       /* 0x24c: state bitfield (0x800000 = "ticked this frame") */
    unsigned int flags250;       /* 0x250: state bitfield (input/pad related) */
    unsigned char pad2[0x99];    /* 0x254 .. 0x2ec */
    unsigned char counter2ed;    /* 0x2ed: per-object countdown, decremented each frame */
    unsigned char pad3[0x04];    /* 0x2ee .. 0x2f1 */
    unsigned char id2f2;         /* 0x2f2: id handed to fn_420230 */
    unsigned char pad4[0x12];    /* 0x2f3 .. 0x304 */
    unsigned char key305;        /* 0x305: current key (port A) */
    unsigned char prev306;       /* 0x306: previous key (port A) */
    unsigned char pad5[0x01];    /* 0x307 */
    unsigned char prev308;       /* 0x308: previous key (port B) */
    unsigned char key309;        /* 0x309: current key (port B) */
} Obj44bc20;

extern unsigned int *g_004b5c58;   /* mode / scene word */
extern int g_004c651c;             /* live object count */
extern Obj44bc20 *g_004c6560;      /* object that owns this pass */
extern Obj44bc20 *g_00a2d660[];    /* object pointer table */

extern int __fastcall fn_4382b0(Obj44bc20 *o);
extern int __fastcall fn_42f870(Obj44bc20 *o);
extern void __fastcall fn_432d70(Obj44bc20 *o, int key);
extern void __fastcall fn_420230(Obj44bc20 *o, int id);

void __fastcall t_44d100(void)
{
    Obj44bc20 *self = g_004c6560;
    int i;

    if ((*g_004b5c58 & 0x202000) != 0)
        return;
    if ((self->flags248 & 0x780000) != 0)
        return;

    for (i = 0; i < g_004c651c; i++) {
        Obj44bc20 *o = g_00a2d660[i];

        if ((o->flags248 & 0x20000000) != 0)
            continue;
        if ((o->flags250 & 0x3020) != 0)
            continue;
        if ((o->flags24c & 0x20000000) != 0)
            continue;
        if (fn_4382b0(o) != 0)
            continue;
        if (fn_42f870(o) != 0)
            continue;
        if ((o->flags248 & 0x12780000) != 0)
            continue;
        if (o->key305 != 0 && o->key305 != o->prev306)
            continue;
        if (o->key309 != 0 && o->key309 != o->prev308)
            continue;

        if ((o->flags24c & 0x1000000) != 0) {
            fn_432d70(o, o->field18);
            continue;
        }
        if ((o->flags250 & 0x200) != 0) {
            if ((o->flags250 & 0x4000) == 0)
                fn_432d70(o, o->field18);
            continue;
        }
        if (o->key309 != 0x35 && o->key309 != 0x37 &&
            o->key309 != 0x34 && o->key309 != 0x36) {
            if ((o->key305 != 0 && o->key309 != 0x51) ||
                (o->flags250 & 0x40000) != 0)
                fn_432d70(o, o->field18);
            o->flags24c |= 0x800000;
        }
    }

    for (i = 0; i < g_004c651c; i++) {
        Obj44bc20 *o = g_00a2d660[i];

        if (o->counter2ed != 0)
            o->counter2ed--;
        if ((o->flags24c & 0x800000) != 0)
            fn_420230(o, o->id2f2);
    }

    if (self->counter2ed != 0)
        self->counter2ed--;
}
