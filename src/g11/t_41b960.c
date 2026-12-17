/*
 * probes/r_41b960/READABLE.c -- Clean C reconstruction of 0x0041b960
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041b960..0x0041b9e0 (126 B code / 128 B span, TU 11, GAME).
 * - Semantics: Builds a 0x1c-byte GPU primitive on the stack (in a 0x28-byte
 *   frame): code = 0x2c0; two short fields computed as
 *   (input * 80 / 100) * 128 - 1, or 0 when the corresponding input is zero;
 *   trailing dword = 1.  Passes &prim to fn_458210 via fastcall ECX.
 * - Inputs: ECX = int a, EDX = int b.  No globals or strings referenced.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B built, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Prim {
    int code;
    unsigned char pad0[0xc];
    short u;
    short v;
    unsigned char pad1[4];
    int tail;
    unsigned char reserved[0xc];
} Prim;

extern void __fastcall fn_458210(Prim *p);

void __fastcall t_41b960(int a, int b)
{
    Prim prim;
    prim.code = 0x2c0;
    if (a != 0)
        prim.u = (short)((a * 80 / 100) * 128 - 1);
    else
        prim.u = 0;
    if (b != 0)
        prim.v = (short)((b * 80 / 100) * 128 - 1);
    else
        prim.v = 0;
    prim.tail = 1;
    fn_458210(&prim);
}
