/*
 * src/g11/t_415be0.c -- Clean C reconstruction of 0x00415be0 (48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00415be0..0x00415c10 (TU 11, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void * __fastcall fn_415b20(int a, int b);
extern void * __fastcall fn_415290(void *a, int b);

int __fastcall t_415be0(int search)
{
    void *p;
    int r = 0;
    p = fn_415b20(search, 0x10000);
    if (p) {
        r = (int)fn_415290(p, 7);
    }
    return r;
}
