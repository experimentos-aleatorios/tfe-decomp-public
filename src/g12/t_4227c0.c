/*
 * probes/r_4227c0/READABLE.c -- Clean C reconstruction of 0x004227c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004227c0..0x00422a75 (693 B code / 704 B span, TU 12 / GAME).
 * - Semantics: Entity action/combat dispatch check. Calls fn_4212c0 and
 *   fn_421420; handles guarded early return/fn_420cf0/fn_421900 when flag
 *   0x800 is set and attr 0x10 is clear. Sets flag 0x800, filters up to 4
 *   sub-entries from g_004b3378 via fn_409e00 into a local short[4] table,
 *   and either rolls random fallback actions (when none pass) or dispatches
 *   through fn_420880 / fn_4208d0 / fn_4210b0 depending on flags_2e8 and
 *   next->flags_2e8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Sub4227c0 {
    unsigned char pad0[0x6];
    unsigned short f6;
} Sub4227c0;

typedef struct S4227c0 {
    unsigned char pad0[0x18];
    struct S4227c0 *next;
    unsigned char pad1c[0x2c - 0x1c];
    unsigned char *sub2c;
    unsigned char pad30[0x24c - 0x30];
    unsigned int field_24c;
    unsigned char pad250[0x294 - 0x250];
    unsigned int field_294;
    unsigned char pad298[0x2e8 - 0x298];
    unsigned short flags_2e8;
    unsigned char pad2ea[0x305 - 0x2ea];
    unsigned char field_305;
    unsigned char pad306[0x309 - 0x306];
    unsigned char field_309;
} S4227c0;

extern Sub4227c0 * __fastcall fn_409e00(S4227c0 *self, int idx, int zero);
extern int __fastcall fn_4201e0(int a);
extern int __fastcall fn_4204e0(void *p);
extern int __fastcall fn_420510(void *p);
extern void __fastcall fn_4206f0(void *p);
extern void __fastcall fn_420880(void *self, short *table, short arg);
extern void __fastcall fn_4208d0(S4227c0 *self);
extern int __fastcall fn_420cf0(S4227c0 *self);
extern void __fastcall fn_4210b0(void *self, unsigned char flag);
extern unsigned char __fastcall fn_4212c0(S4227c0 *self);
extern int __fastcall fn_421420(void *e, int param);
extern int __fastcall fn_421790(S4227c0 *self);
extern int __fastcall fn_421820(void *o);
extern int __fastcall fn_421900(void *self, unsigned char param);
extern int __fastcall fn_422790(void *p);

extern short g_004b3378[4];

void __fastcall t_4227c0(S4227c0 *self, int param)
{
    short arr[4];
    unsigned char val;
    short count;
    int i;
    unsigned short flags;

    val = fn_4212c0(self);
    if (fn_421420(self, param) != 0)
        return;

    if ((self->flags_2e8 & 0x800) && !(self->field_294 & 0x10)) {
        if (self->field_309 != 0)
            return;
        if (fn_420510(self) && (self->field_24c & 0x80000) && fn_421790(self)) {
            fn_420cf0(self);
            return;
        }
        if (param > 300 && (self->flags_2e8 & 0x800))
            return;
        if (fn_421900(self, 0) != 0)
            return;
    }

    self->flags_2e8 |= 0x800;
    count = 0;
    for (i = 0; i < 4; i++) {
        Sub4227c0 *sub = fn_409e00(self, self->sub2c[g_004b3378[i]], 0);
        if (sub != 0) {
            if (param > 300) {
                if (sub->f6 > param) {
                    arr[count] = g_004b3378[i];
                    count++;
                }
            } else {
                arr[count] = g_004b3378[i];
                count++;
            }
        }
    }

    if (count == 0) {
        if (fn_4201e0(0xff) > (val >> 1)) {
            if (fn_4201e0(2) != 0) {
                if (fn_4201e0(2) != 0) {
                    fn_4210b0(self, 0);
                    return;
                }
                fn_4210b0(self, 1);
                return;
            }
            fn_4206f0(self);
            if (fn_4201e0(2) != 0)
                return;
            self->field_305 = 5;
            return;
        }
        if (fn_422790(self) == 0)
            return;
        fn_4208d0(self);
        return;
    }

    flags = self->flags_2e8;
    if (flags & 0x20) {
        if (fn_421820(self) != 0) {
            fn_420880(self, arr, count);
            return;
        }
        if (fn_421900(self, 0) != 0)
            return;
        fn_4210b0(self, 0);
        return;
    }

    if ((!(flags & 0x1f) && !(flags & 0x80)) ||
        ((flags & 0x1f) && !(self->next->flags_2e8 & 0x20))) {
        if (fn_4204e0(self) != 0) {
            fn_4210b0(self, 1);
            return;
        }
        if (fn_421900(self, 0) != 0)
            return;
        if (fn_422790(self) != 0 && fn_4201e0(8) == 0) {
            fn_4208d0(self);
            return;
        }
        fn_420880(self, arr, count);
        return;
    }

    if ((flags & 0x1f) && (self->next->flags_2e8 & 0x20)) {
        if (fn_4204e0(self) != 0) {
            fn_4210b0(self, 1);
            return;
        }
        if (fn_422790(self) != 0 && fn_4201e0(8) == 0) {
            fn_4208d0(self);
            return;
        }
        fn_420880(self, arr, count);
        return;
    }
}
