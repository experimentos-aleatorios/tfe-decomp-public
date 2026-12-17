/*
 * src/g00/t_406540.c -- Clean C reconstruction of 0x00406540 (58 B + 6 B align = 64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00406540..0x00406580 (TU 0, GAME).
 * - Semantics: Given a nonzero handle/value `x` (ecx, __fastcall), scans a 24-entry int
 *   table at 0x00a6a720..0x00a6a77f; for each slot equal to `x`, calls fn_458150(0, 1<<i)
 *   and clears the slot to 0. No-op when x == 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a6a720[24];
extern void __fastcall fn_458150(int a, int b);

void __fastcall t_406540(int x)
{
    int i;

    if (x == 0)
        return;

    for (i = 0; i < 24; i++) {
        if (g_00a6a720[i] == x) {
            fn_458150(0, 1 << i);
            g_00a6a720[i] = 0;
        }
    }
}
