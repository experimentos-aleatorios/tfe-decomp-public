/*
 * probes/r_4219e0/READABLE.c -- Clean C reconstruction of 0x004219e0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004219e0..0x00421dcd (1005 B code / 1008 B span, TU 12 / GAME).
 * - Semantics: Entity AI/action state machine and sub-entry dispatch. Calls
 *   fn_4212c0 and fn_421420; handles guarded state transitions (0x800, 0x100,
 *   0x200, 0x400) and filters up to 4 sub-entries from g_004b3378 via fn_409e00
 *   into a local short[4] table. If none qualify, handles fallback actions via a
 *   switch on field_2f2 (4, 12, 32, 36); otherwise dispatches via fn_420880,
 *   fn_4210b0, fn_421820, fn_421900 depending on flags_2e8 and next->flags_2e8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */
typedef struct Sub4219e0 {
    unsigned char pad0[0x6];
    unsigned short f6;
} Sub4219e0;

typedef struct Obj {
    unsigned char pad0[0x18];
    struct Obj *next;
    unsigned char pad1[0x2c - 0x1c];
    unsigned char *field_2c;
    unsigned char pad2[0x24c - 0x30];
    unsigned int field_24c;
    unsigned char pad3[0x294 - 0x250];
    unsigned int field_294;
    unsigned char pad4[0x2e8 - 0x298];
    unsigned short flags_2e8;
    unsigned char pad5[0x2f2 - 0x2ea];
    unsigned char field_2f2;
    unsigned char pad6[0x305 - 0x2f3];
    unsigned char field_305;
    unsigned char pad7[0x309 - 0x306];
    unsigned char field_309;
} Obj;

extern short g_004b3378[4];

extern Sub4219e0 * __fastcall fn_409e00(Obj *self, int idx, int zero);
extern int __fastcall fn_4201e0(int a);
extern int __fastcall fn_4204e0(Obj *p);
extern int __fastcall fn_420510(Obj *p);
extern void __fastcall fn_4206f0(Obj *p);
extern void __fastcall fn_420880(Obj *this, short *table, short arg);
extern int __fastcall fn_420cf0(Obj *p);
extern int __fastcall fn_420ee0(Obj *p, int param);
extern void __fastcall fn_4210b0(Obj *self, unsigned char flag);
extern int __fastcall fn_421160(Obj *obj);
extern int __fastcall fn_421210(Obj *obj);
extern unsigned char __fastcall fn_4212c0(Obj *self);
extern int __fastcall fn_4213d0(Obj *self);
extern int __fastcall fn_421420(Obj *e, int param);
extern int __fastcall fn_421790(Obj *self);
extern int __fastcall fn_421820(Obj *o);
extern int __fastcall fn_421900(Obj *self, unsigned char param);

void __fastcall t_4219e0(Obj *self, int param)
{
    unsigned char byte14;
    short table[4];
    unsigned short flags;
    short count;
    int i;

    byte14 = fn_4212c0(self);
    if (fn_421420(self, param) != 0)
        return;

    if (self->flags_2e8 & 0x800) {
        if ((self->field_294 & 0x8000) && (self->next->flags_2e8 & 0x20)) {
            if (fn_4204e0(self) == 0) {
                if (self->field_2f2 != 0x0a) {
                    if (self->flags_2e8 & 0x10)
                        goto label_d48;
                    if (fn_421160(self) != 0)
                        return;
                } else {
                    if (self->flags_2e8 & 0x08)
                        goto label_d48;
                    if (fn_421210(self) != 0)
                        return;
                }
            }
        }
        if (!(self->field_294 & 0x10)) {
            if (self->field_309 != 0)
                return;
            if (self->field_305 == 4 || self->field_305 == 2 || self->field_305 == 3)
                return;
            if (fn_420510(self) != 0 && (self->field_24c & 0x80000) && fn_421790(self) != 0) {
                fn_420cf0(self);
                return;
            }
            if (param > 0xfa)
                return;
            if (fn_421900(self, 1) != 0)
                return;
        }
    }

    self->flags_2e8 |= 0x800;

    flags = self->flags_2e8;
    if (flags & 0x100) {
        if (!(self->field_24c & 0x100))
            fn_4210b0(self, 1);
        else
            fn_420cf0(self);
        self->flags_2e8 = (unsigned short)((self->flags_2e8 & 0xfeff) | 0x0200);
        return;
    }
    if (flags & 0x0200) {
        if (!(self->field_24c & 0x100))
            fn_4210b0(self, 1);
        else
            fn_420cf0(self);
        self->flags_2e8 = (unsigned short)((self->flags_2e8 & 0xfdff) | 0x0400);
        return;
    }
    if (flags & 0x0400) {
        if (!(self->field_24c & 0x100))
            fn_4210b0(self, 1);
        else
            fn_420cf0(self);
        fn_4210b0(self, 1);
        self->flags_2e8 &= 0xfbff;
        return;
    }

    count = 0;
    for (i = 0; i < 4; i++) {
        Sub4219e0 *sub = fn_409e00(self, self->field_2c[g_004b3378[i]], 0);
        if (sub != 0) {
            if (param > 0xfa) {
                if (sub->f6 > param) {
                    table[count] = g_004b3378[i];
                    count++;
                }
            } else {
                table[count] = g_004b3378[i];
                count++;
            }
        }
    }

    if (count == 0) {
        switch (self->field_2f2) {
        case 4:
            goto L_case;
        case 12:
            goto L_case;
        case 32:
            goto L_case;
        case 36:
            goto L_case;
        default:
            fn_4206f0(self);
            return;
        }
L_case:
        {
            int d = (int)byte14 / fn_4213d0(self);
            if (fn_4201e0(0xff) > d) {
                if (fn_420510(self) != 0 && (self->field_24c & 0x80000) && fn_421790(self) != 0) {
                    fn_420cf0(self);
                    return;
                }
                fn_4206f0(self);
                return;
            }
            if (fn_420ee0(self, param) != 0 && self->field_2f2 == 0x20)
                self->flags_2e8 |= 0x100;
            return;
        }
    }

    flags = self->flags_2e8;
    if (!(flags & 0x20) && !(flags & 0x80)) {
        if ((!(flags & 0x1f) && !(flags & 0x80)) ||
            ((flags & 0x1f) && !(self->next->flags_2e8 & 0x20))) {
            if (fn_4204e0(self) != 0) {
                fn_4210b0(self, 1);
                return;
            }
            if (fn_421900(self, 1) != 0)
                return;
            fn_420880(self, table, count);
            return;
        }
        if ((flags & 0x1f) && (self->next->flags_2e8 & 0x20)) {
            if (fn_4204e0(self) != 0) {
label_d48:
                fn_4210b0(self, 1);
                return;
            }
            fn_420880(self, table, count);
            return;
        }
        return;
    }

    if (fn_421820(self) != 0) {
        fn_420880(self, table, count);
        return;
    }
    if (fn_421900(self, 1) != 0)
        return;
    fn_4210b0(self, 0);
}
