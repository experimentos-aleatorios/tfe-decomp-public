/*
 * src/g00/t_406400.c -- Clean C reconstruction of 0x00406400 (65 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00406400..0x00406450 (TU 0, GAME).
 * - Semantics: If arg is NULL, returns. Otherwise scans 24-slot array at 0x00a6a720;
 *   for each slot equal to arg, calls fn_458150(0, 1<<i) and clears the slot, then
 *   calls fn_408fa0(arg).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a6a720[24];
extern void __fastcall fn_408fa0(int x);
extern void __fastcall fn_458150(int a, int b);

void __fastcall t_406400(int arg)
{
    int i;
    if (arg == 0)
        return;
    for (i = 0; i < 24; i++) {
        if (g_00a6a720[i] == arg) {
            fn_458150(0, 1 << i);
            g_00a6a720[i] = 0;
        }
    }
    fn_408fa0(arg);
}
