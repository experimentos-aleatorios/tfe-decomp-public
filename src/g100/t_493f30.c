#include <stdio.h>
#include <string.h>
/*
 * probes/r_493f30/cand.c -- Clean C reconstruction of 0x00493f30 (178 B code / 192 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493f30 (TU 100, GAME).
 * - Semantics: Looks up a descriptor by index from tbl60 (flag!=0, idx+=16) or tbl50.
 *   If NULL, stores error 0x31 and adjusted index into ctx and calls ctx handler.
 *   If descriptor not yet serialized (flag at +0x114 == 0), emits header 0xC4,
 *   sum+0x13, adjusted index, 16 count bytes, sum payload bytes via output helpers,
 *   then marks descriptor serialized.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj493f30 Obj493f30;
typedef struct Ctx493f30 Ctx493f30;
typedef struct Desc493f30 Desc493f30;

struct Ctx493f30 {
    void (__fastcall *handler)(Obj493f30 *self); /* +0x00 */
    char pad4[0x10];
    int errCode;  /* +0x14 */
    int errParam; /* +0x18 */
};

struct Desc493f30 {
    unsigned char data[0x114];
    int serialized; /* +0x114 */
};

struct Obj493f30 {
    Ctx493f30 *ctx;        /* +0x00 */
    char pad4[0x4C];
    Desc493f30 *tbl50[4];  /* +0x50 */
    Desc493f30 *tbl60[4];  /* +0x60 */
};

extern void __fastcall fn_493a00(Obj493f30 *self, int val);
extern void __fastcall fn_493a40(Obj493f30 *self, int val);
extern void __fastcall fn_493a60(Obj493f30 *self, int val);

void __fastcall t_493f30(Obj493f30 *self, int idx, int flag)
{
    Desc493f30 *desc;
    int i;
    int sum;

    if (flag) {
        desc = self->tbl60[idx];
        idx += 16;
    } else {
        desc = self->tbl50[idx];
    }

    if (!desc) {
        self->ctx->errCode = 0x31;
        self->ctx->errParam = idx;
        self->ctx->handler(self);
    }

    if (desc->serialized == 0) {
        fn_493a40(self, 0xC4);

        sum = 0;
        for (i = 1; i <= 16; i++) {
            sum += desc->data[i];
        }

        fn_493a60(self, sum + 0x13);
        fn_493a00(self, idx);

        for (i = 1; i <= 16; i++) {
            fn_493a00(self, desc->data[i]);
        }

        for (i = 0; i < sum; i++) {
            fn_493a00(self, desc->data[i + 0x11]);
        }

        desc->serialized = 1;
    }
}