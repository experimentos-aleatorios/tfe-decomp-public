/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00430160..0x004301d8 (120 B code / 128 B span, TU 14)
 * - Semantics: fetches a sub-object via fn_433c50, clears bit 0x10 on its first
 *   byte, computes/updates an offset via fn_4306e0+fn_4305e0, then applies
 *   fn_42f800 and conditionally triggers fn_42f560(0x12, 0x80000).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj Obj;

extern void *__fastcall fn_433c50(void *self, int flag, int *outMask);
extern int __fastcall fn_4306e0(Obj *a, Obj *b, int off, int *out);
extern void __fastcall fn_4305e0(Obj *self, int val);
extern int __fastcall fn_42f800(Obj *a, unsigned char *b);
extern void __fastcall fn_42f560(Obj *self, int a, int b);

int __fastcall t_430160(Obj *self, Obj *arg2, int a3, int a4, int off)
{
    int outMask;
    int out;
    unsigned char *p;

    p = (unsigned char *)fn_433c50(self, 1, &outMask);
    if (p) {
        *p &= 0xEF;
        fn_4305e0(self, fn_4306e0(self, arg2, off, &out));
        if (fn_42f800(self, p)) {
            fn_42f560(self, 0x12, 0x80000);
        }
        return 1;
    }
    return 0;
}
