/*
 * probes/r_498680/READABLE.c -- Clean C reconstruction of 0x00498680
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498680..0x004986ac (44 B code / 48 B span, TU 101).
 * - Semantics: If the object at +0x0C is clear and len > 0, iterates over
 *   `len` bytes from `str`, sign-extending each byte and calling fn_498410
 *   (ecx=this, edx=char, stack=1) for each.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj498680 {
    char pad0[0x0C];
    int field0C;
} Obj498680;

extern void __fastcall fn_498410(Obj498680 *obj, int ch, int flag);

void __fastcall t_498680(Obj498680 *obj, const char *str, unsigned int len)
{
    Obj498680 *o = obj;
    const char *p = str;

    if (o->field0C == 0) {
        unsigned int n = len;
        if (n > 0) {
            do {
                fn_498410(o, (int)*p, 1);
                p++;
                n--;
            } while (n != 0);
        }
    }
}
