/*
 * src/g00/t_406620.c -- Clean C reconstruction of 0x00406620 (45 B + 3 B align = 48 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00406620..0x00406650 (TU 0, GAME region).
 * - Semantics: Tests the mask 1 << i for i = 0..23 by calling fn_4581b0.
 *   Returns the first index whose result is 0 or 3; otherwise returns 23.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int __fastcall fn_4581b0(int mask);

int __fastcall t_406620(void)
{
    unsigned int i;

    for (i = 0; i < 24; i++) {
        int result = fn_4581b0(1 << i);
        if (result == 0 || result == 3)
            return (int)i;
    }
    return 23;
}
