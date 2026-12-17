/*
 * src/g00/t_42fac0.c -- Clean C reconstruction of 0x0042fac0 (117 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042fac0..0x0042fb40 (TU 14). Single direct caller.
 * - Semantics: Tests object flag bit0 and arg2[0x30]==0x84; on match sets obj->byte_02ed=0x14,
 *   calls fn_430580(obj,arg2), fn_4306e0(obj,0,0x25,&local) -> fn_4305e0(obj,r), and if
 *   obj->word_02c2 <= 0 resets it to 0 and calls fn_42f560(obj,0x12,0x100000). Returns 1/0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B span, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct Obj {
    unsigned char pad_0000[0x248];
    unsigned char flags;            /* 0x248 */
    unsigned char pad_0249[0x2c2 - 0x249];
    short word_02c2;               /* 0x2c2 */
    unsigned char pad_02c4[0x2ed - 0x2c4];
    unsigned char byte_02ed;        /* 0x2ed */
} Obj;

extern void __fastcall fn_430580(Obj *a, void *b);
extern int  __fastcall fn_4306e0(Obj *a, int b, int c, void *d);
extern void __fastcall fn_4305e0(Obj *a, int b);
extern void __fastcall fn_42f560(Obj *a, int b, int c);

int __fastcall t_42fac0(Obj *obj, void *arg2, int unused)
{
    int local = 0;

    if ((obj->flags & 0x01) && (((unsigned char *)arg2)[0x30] == 0x84)) {
        obj->byte_02ed = 0x14;
        fn_430580(obj, arg2);

        {
            int r = fn_4306e0(obj, 0, 0x25, &local);
            fn_4305e0(obj, r);
        }

        if (obj->word_02c2 <= 0) {
            obj->word_02c2 = 0;
            fn_42f560(obj, 0x12, 0x100000);
        }

        return 1;
    }
    return 0;
}
