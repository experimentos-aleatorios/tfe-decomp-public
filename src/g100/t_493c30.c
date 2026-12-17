/*
 * probes/r_493c30/READABLE.c -- Clean C reconstruction of 0x00493c30
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493c30 (TU 100, GAME), 220 B code / 224 B span.
 * - Semantics:
 *   - Accumulate fn_493d10(self, item->field_10) over self->count items
 *     (array at +0x3c, stride 0x54) into a sum.
 *   - If field_ac == 0, field_dc == 0 and field_30 == 8, set a flag and clear
 *     it when any item has field_14 > 1 or field_18 > 1.  If the sum is
 *     nonzero and the flag still holds, write 0x4a into the vtable's +0x14
 *     slot and invoke the vtbl->fn_04 virtual method with edx = 0.
 *   - Dispatch: field_ac -> fn_493de0(self, 0xc9); else field_dc ->
 *     fn_493de0(self, 0xc2); else -> fn_493de0(self, flag ? 0xc0 : 0xc1).
 * - Inputs: `self` in ECX (__fastcall); no globals or literals referenced.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 224/224 B, 0 differing bytes, relocs=4; lawcheck --strict-code
 *   CLEAN; verify.py --plant PLANT OK.
 */

typedef struct Item {
    char pad0[0x10];
    int field_10;
    int field_14;
    int field_18;
    char pad1c[0x54 - 0x1c];
} Item; /* sizeof == 0x54 */

struct Obj;

typedef struct Vtbl {
    char pad0[4];
    void (__fastcall *fn_04)(struct Obj *self, int edx);
    char pad8[0xc];
    int field_14;
} Vtbl;

typedef struct Obj {
    Vtbl *vtbl;
    char pad04[0x2c];
    int field_30;
    int count;      /* 0x34 */
    char pad38[4];
    Item *items;    /* 0x3c */
    char pad40[0x6c];
    int field_ac;   /* 0xac */
    char padb0[0x2c];
    int field_dc;   /* 0xdc */
} Obj;

extern int __fastcall fn_493d10(Obj *self, int arg);
extern void __fastcall fn_493de0(Obj *self, int arg);

void __fastcall t_493c30(Obj *self)
{
    int sum;
    int i;
    int flag;
    Item *p;

    sum = 0;
    flag = 0;

    p = self->items;
    i = 0;
    while (i < self->count) {
        sum += fn_493d10(self, p->field_10);
        i++;
        p++;
    }

    if (self->field_ac == 0 && self->field_dc == 0 && self->field_30 == 8) {
        Item *q;
        int c;

        flag = 1;
        c = self->count;
        q = self->items;
        if (c > 0) {
            do {
                if (q->field_14 > 1 || q->field_18 > 1) {
                    flag = 0;
                }
                q++;
                c--;
            } while (c != 0);
        }

        if (sum != 0 && flag) {
            self->vtbl->field_14 = 0x4a;
            flag = 0;
            self->vtbl->fn_04(self, 0);
        }
    } else {
        flag = 0;
    }

    if (self->field_ac) {
        fn_493de0(self, 0xc9);
        return;
    }
    if (self->field_dc) {
        fn_493de0(self, 0xc2);
        return;
    }
    if (flag) {
        fn_493de0(self, 0xc0);
    } else {
        fn_493de0(self, 0xc1);
    }
}
