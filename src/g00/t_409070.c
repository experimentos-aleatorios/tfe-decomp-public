/*
 * probes/r_409070/READABLE.c -- clean C reconstruction of 0x00409070 (389 B code / 400 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00409070..0x004091f9 (TU 0, GAME). Exported as t_409070.
 * - Semantics: per-frame entity update tick (PS1-style "TU/entity" object).
 *     1. Early-out if the entity is deactivated (1<<0x20 / 1<<0x200 in active@0x250).
 *     2. When gated by flags@0x294 & 0x8 (and not & 0x100), latch the requested sub-mode
 *        from src306@0x306 into cur305@0x305 and src308@0x308 into cur309@0x309, and
 *        refresh prev302@0x302 <- src303@0x303 unless the mode is a "no refresh" mode
 *        (8, 4, 0xc, 0xd, 0xe / sub-byte 0x40) or the counter@0x2c0 has not exceeded 50.
 *     3. Mirror src30b@0x30b into cur30a@0x30a while state@0x298 & 0x8.
 *     4. Dispatch the behaviour tick by cur309 / cur305:
 *          cur309 in (1..0x7e)      -> fn_40bb70 + result@0x268 = fn_409b30
 *          cur305 == 0              -> result = fn_409200
 *          otherwise                -> result = fn_4094c0, then a switch on cur305
 *                                      (case 2: nothing, case 4: fn_40bb70 if mode@0x2f2 >= 2,
 *                                       case 16/18: fn_40bb70).
 *     5. Secondary state machine on cur30a: 0x7f = idle (return), non-zero = fn_409b90,
 *        zero = clear the "flags & 0x8" shadow into state@0x298 unless the entity is a
 *        managed/child object (flags & 0x1000, fn_42f7e0 != 0) or uses one of the
 *        special modes (0, 1, 4, 9).
 * - Inputs: self (ECX under /Gr fastcall). Outputs: side effects on the entity plus the
 *   -1/0/1 status cached in result@0x268.
 * - Struct Ent409070 mirrors the verified field offsets used by this and the callee set;
 *   all callees are declared with their verified prototypes.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 400/400 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Ent409070 {
    unsigned char pad000[0x250];
    unsigned int  active;      /* 0x250: 1<<5 = free, 1<<9 = pending removal */
    unsigned char pad254[0x268 - 0x254];
    int           result;      /* 0x268: cached tick result */
    unsigned char pad26c[0x294 - 0x26c];
    unsigned int  flags;       /* 0x294: 0x8 = latched, 0x100 = locked, 0x1000 = managed */
    unsigned int  state;       /* 0x298: shadow of flags */
    unsigned char pad29c[0x2c0 - 0x29c];
    short         counter;     /* 0x2c0: frames alive / cooldown */
    unsigned char pad2c2[0x2f2 - 0x2c2];
    unsigned char mode;        /* 0x2f2: sub-mode selector */
    unsigned char pad2f3[0x302 - 0x2f3];
    unsigned char prev302;     /* 0x302: previous source byte */
    unsigned char src303;      /* 0x303: next source byte */
    unsigned char pad304[0x305 - 0x304];
    unsigned char cur305;      /* 0x305: latched mode */
    unsigned char src306;      /* 0x306: requested mode */
    unsigned char pad307[0x308 - 0x307];
    unsigned char src308;      /* 0x308: requested action */
    unsigned char cur309;      /* 0x309: latched action */
    unsigned char cur30a;      /* 0x30a: latched animation/state id */
    unsigned char src30b;      /* 0x30b: requested animation/state id */
} Ent409070;

extern int  __fastcall fn_409200(Ent409070 *self);
extern int  __fastcall fn_4094c0(Ent409070 *self);
extern int  __fastcall fn_409b30(Ent409070 *self);
extern void __fastcall fn_409b90(Ent409070 *self);
extern void __fastcall fn_40bb70(Ent409070 *self);
extern int  __fastcall fn_42f7e0(Ent409070 *self);

void __fastcall t_409070(Ent409070 *self)
{
    unsigned char v;

    if (self->active & 0x20)
        return;
    if (self->active & 0x200)
        return;

    if ((self->flags & 0x8) && !(self->flags & 0x100)) {
        unsigned char mode = self->src306;
        unsigned char action = self->src308;

        self->cur305 = mode;
        self->cur309 = action;
        if (mode != 8 && mode != 4 && self->counter > 50 &&
            mode != 0xc && mode != 0xd && mode != 0xe && action != 0x40)
            self->prev302 = self->src303;
    }

    if (self->cur30a != 0 && self->src30b != 0x7f && (self->state & 0x8))
        self->cur30a = self->src30b;

    v = self->cur309;
    if (v != 0x7f && v != 0) {
        fn_40bb70(self);
        self->result = fn_409b30(self);
    } else if (self->cur305 == 0) {
        self->result = fn_409200(self);
    } else {
        self->result = fn_4094c0(self);
        switch (self->cur305) {
        case 2:
            /* mode 2 needs no extra pose work */
            break;
        case 4:
            if (self->mode >= 2)
                fn_40bb70(self);
            break;
        case 16:
        case 18:
            fn_40bb70(self);
            break;
        }
    }

    v = self->cur30a;
    if (v == 0x7f)
        return;
    if (v != 0) {
        fn_409b90(self);
        return;
    }

    if (!(self->flags & 0x1000) && fn_42f7e0(self) == 0) {
        v = self->cur305;
        if (v != 9 && v != 1 && v != 4 && v != 0)
            return;
    }
    self->state = self->flags & ~0x8;
}
