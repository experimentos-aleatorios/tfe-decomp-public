/*
 * probes/r_44ad30/READABLE.c -- Clean C reconstruction of 0x0044ad30
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044ad30 (166 B code, 176 B span with alignment).
 * - Signature: __fastcall(self, move, stackArg3, stackArg4), declared with
 *   extern callees using the auto-resolved fn_<hex> naming convention.
 * - Semantics: When the actor is not marked skip-update, gather motion data
 *   into a 4-int scratch area, derive a signed position from the actor's
 *   current position minus the gathered value divided by 16, remember the
 *   previous position, and conditionally emit a draw/update request.  The
 *   actor's previous position is then copied from its current position.
 * - Verification: 176/176 B, 0 differing bytes; lawcheck --strict-code CLEAN;
 *   verify.py --plant PLANT OK.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Actor44ad30 {
    unsigned char pad0[0x1e8];
    int source;
    unsigned char pad1ec[0x248 - 0x1ec];
    unsigned char optionFlags;
    unsigned char pad249[0x294 - 0x249];
    unsigned int status;
    unsigned char pad298[0x2a0 - 0x298];
    short activeCount;
    unsigned char pad2a2[0x2a8 - 0x2a2];
    short position;
    unsigned char pad2aa[0x2ba - 0x2aa];
    short previousPosition;
    unsigned char pad2bc[0x2ec - 0x2bc];
    unsigned char skipUpdate;
} Actor44ad30;

typedef struct Move44ad30 {
    unsigned char pad0[4];
    short headingDelta;
} Move44ad30;

extern void __fastcall fn_40c380(Actor44ad30 *self, int source, int *out);
extern int  __fastcall fn_40a370(Actor44ad30 *self, int *scratch);
extern void __fastcall fn_441290(Actor44ad30 *self, int headingDelta);
extern void __fastcall fn_44a710(Actor44ad30 *self, Move44ad30 *move,
                                 int arg3, int arg4,
                                 int position, int previousPosition, int value);

void __fastcall t_44ad30(Actor44ad30 *self, Move44ad30 *move, int arg3, int arg4)
{
    int scratch[4];
    int position;
    int previousPosition;

    if (self->skipUpdate)
        return;

    fn_40c380(self, self->source, scratch);
    scratch[1] = fn_40a370(self, scratch);

    position = (int)self->position - (scratch[1] >> 4);
    previousPosition = (int)self->previousPosition;

    fn_441290(self, move->headingDelta);

    if (self->activeCount != 0 &&
        ((self->status & 0x1000u) != 0 || (self->optionFlags & 0x20u) != 0)) {
        fn_44a710(self, move, arg3, arg4,
                  position, previousPosition, scratch[1]);
    }

    self->previousPosition = self->position;
}
