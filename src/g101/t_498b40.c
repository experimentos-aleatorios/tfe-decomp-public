/*
 * probes/r_498b40/READABLE.c -- Clean C reconstruction of 0x00498b40
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498b40..0x00498c20 (220 B code / 224 B span, TU 101, GAME).
 * - Semantics: Calls fn_498620(self->ctx), determines mode flag (!self->field134),
 *   zeroes 4 done flags, then iterates self->ec_count entries at self+0xF0.
 *   When flag is set (and self->field13C == 0), uses obj+0x14 index into
 *   self->field50; otherwise uses obj+0x18 index into self->field60. For each
 *   unseen index, lazily creates slot via fn_493930(self) if NULL and calls
 *   fn_497540(self, *slot, ctx->field5C[idx]).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 224/224 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct EcEntry {
    void *obj;
} EcEntry;

typedef struct Ctx498b40 {
    unsigned char pad00[0x5C];
    void *field5C[4];      /* +0x5C */
} Ctx498b40;

typedef struct Obj498b40 {
    unsigned char pad00[0x50];
    void *field50[4];      /* +0x50 */
    void *field60[4];      /* +0x60 */
    unsigned char pad70[0xEC - 0x70];
    int ec_count;          /* +0xEC */
    EcEntry entries[1];    /* +0xF0 */
    unsigned char padF4[0x134 - 0xF4];
    int field134;          /* +0x134 */
    unsigned char pad138[0x13C - 0x138];
    int field13C;          /* +0x13C */
    unsigned char pad140[0x164 - 0x140];
    Ctx498b40 *ctx;        /* +0x164 */
} Obj498b40;

extern void __fastcall fn_498620(Ctx498b40 *ctx);
extern void *__fastcall fn_493930(Obj498b40 *self);
extern void __fastcall fn_497540(Obj498b40 *self, void *a, void *b);

void __fastcall t_498b40(Obj498b40 *self)
{
    int done[4];
    Ctx498b40 *ctx;
    int flag;
    int i;
    EcEntry *entry;

    ctx = self->ctx;
    fn_498620(ctx);

    flag = !self->field134;
    for (i = 0; i < 4; i++) {
        done[i] = 0;
    }

    i = 0;
    if (self->ec_count <= 0) {
        return;
    }

    entry = self->entries;
    for (;;) {
        void *obj = entry->obj;
        int idx;
        void **slot;

        if (flag) {
            if (self->field13C != 0) {
                goto next;
            }
            idx = *(int *)((char *)obj + 0x14);
        } else {
            idx = *(int *)((char *)obj + 0x18);
        }

        if (done[idx] == 0) {
            slot = flag ? &self->field50[idx] : &self->field60[idx];
            if (*slot == 0) {
                *slot = fn_493930(self);
            }
            fn_497540(self, *slot, ctx->field5C[idx]);
            done[idx] = 1;
        }
    next:
        i++;
        entry++;
        if (i >= self->ec_count) {
            break;
        }
    }
}
