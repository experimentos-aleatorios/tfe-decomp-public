/*
 * probes/r_44f640/READABLE.c -- Clean C reconstruction of 0x0044f640 (122 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044f640..0x0044f6c0 (TU 26, 128 B span incl. padding).
 * - Semantics: __fastcall(mode, param2, param3). Updates frame timing globals.
 *   mode!=0: g_a2d384 = g_4c6554 - g_4c6540; cur = g_4c6554.
 *   mode==0 && param2!=0: cur = g_4c6540 + g_a2d384.
 *   mode==0 && param2==0: cur = g_4c6554.
 *   Common: g_a2d380 = cur - old_g_4c6540; g_4c6540 = cur;
 *   if (param3==0) g_4c6538 = (cur*1000)/60 via signed magic multiply.
 *   if (g_a2d380 <= 0) g_a2d380 = 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (0 differing, 128 B), lawcheck --strict-code CLEAN.
 */

extern int g_004c6538;
extern int g_004c6540;
extern int g_004c6554;
extern int g_00a2d380;
extern int g_00a2d384;

void __fastcall t_44f640(int mode, int param2, int param3)
{
    int cur = g_004c6540;
    int end = g_004c6554;
    int old = cur;
    int delta;

    if (mode != 0) {
        g_00a2d384 = end - cur;
        cur = end;
    } else if (param2 != 0) {
        cur += g_00a2d384;
    } else {
        cur = end;
    }

    delta = cur - old;
    g_004c6540 = cur;
    g_00a2d380 = delta;

    if (param3 == 0) {
        g_004c6538 = (cur * 1000) / 60;
    }

    if (delta <= 0) {
        g_00a2d380 = 1;
    }
}
