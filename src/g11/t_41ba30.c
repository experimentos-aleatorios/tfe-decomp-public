/*
 * probes/r_41ba30/READABLE.c -- Clean C reconstruction of 0x0041ba30 (68 B + 12 B align = 80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041ba30..0x0041ba80 (TU 11, GAME).
 * - Semantics: Given a pointer p (thiscall/fastcall in ECX), compares p->val_2c0 (int16 at
 *   offset 0x2c0) against 0x32. If <= 0x32, writes 5 bytes {5, 0x1d, 6, 0x1e} to offsets
 *   0x2fc..0x2ff; otherwise writes {0x1d, 0x1b, 0x1e, 0x1c}. Leaf function.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct S_41ba30 {
    char _pad0[0x2c0];
    short val_2c0;
    char _pad1[0x3a];
    unsigned char b_2fc;
    unsigned char b_2fd;
    unsigned char b_2fe;
    unsigned char b_2ff;
} S_41ba30;

void __fastcall t_41ba30(S_41ba30 *p)
{
    if (p->val_2c0 <= 0x32) {
        p->b_2fc = 5;
        p->b_2fd = 0x1d;
        p->b_2fe = 6;
        p->b_2ff = 0x1e;
    } else {
        p->b_2fc = 0x1d;
        p->b_2fd = 0x1b;
        p->b_2fe = 0x1e;
        p->b_2ff = 0x1c;
    }
}
