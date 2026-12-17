/*
 * probes/r_421900/READABLE.c -- Clean C reconstruction of 0x00421900
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00421900..0x004219d7 (215 B code, 224 B span, TU 12).
 * - Semantics: Attempts a sequence of attack/action checks on an entity.
 *   Early-outs to fallback if fn_420560 fails. Tries four action branches in
 *   order (0x4205b0/0x421890, 0x4205f0/0x4218c0, 0x421790, 0x421860), then a
 *   fallback path gated by fn_420510, flags24C bit 0x80000, and fn_421790.
 *   Returns 1 if an action was performed, 0 otherwise.
 * - Inputs: ECX = Entity *self, DL = unsigned char param.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Sub2C {
    unsigned char pad[0x51];
    unsigned char field_51;
} Sub2C;

typedef struct Entity {
    unsigned char pad0[0x2C];
    Sub2C *sub2C;                /* 0x2C */
    unsigned char pad30[0x24C - 0x30];
    unsigned int flags24C;       /* 0x24C */
} Entity;

extern int __fastcall fn_420510(Entity *self);
extern int __fastcall fn_420560(Entity *self);
extern int __fastcall fn_4205b0(Entity *self);
extern int __fastcall fn_4205f0(Entity *self);
extern void __fastcall fn_420c70(Entity *self);
extern void __fastcall fn_420cf0(Entity *self);
extern void __fastcall fn_4210b0(Entity *self, unsigned char param);
extern void __fastcall fn_421120(Entity *self);
extern int __fastcall fn_421790(Entity *self);
extern int __fastcall fn_421860(Entity *self);
extern int __fastcall fn_421890(Entity *self);
extern int __fastcall fn_4218c0(Entity *self);

int __fastcall t_421900(Entity *self, unsigned char param)
{
    if (!fn_420560(self))
        goto check_fallback;

    if (fn_4205b0(self)) {
        if (fn_421890(self)) {
            fn_420cf0(self);
            return 1;
        }
    }

    if (fn_4205f0(self)) {
        if (fn_4218c0(self)) {
            fn_421120(self);
            return 1;
        }
    }

    if (fn_421790(self)) {
        if (param && self->sub2C->field_51) {
            fn_420c70(self);
            return 1;
        }
        fn_420cf0(self);
        return 1;
    }

    if (fn_421860(self)) {
        fn_4210b0(self, 1);
        return 1;
    }

check_fallback:
    if (fn_420510(self)) {
        if (self->flags24C & 0x80000) {
            if (fn_421790(self)) {
                fn_420cf0(self);
                return 1;
            }
        }
    }

    return 0;
}
