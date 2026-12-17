/*
 * probes/r_413f70/READABLE.c -- Clean C reconstruction of 0x00413f70
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00413f70..0x004140dc (364 B code / 368 B span, TU 11).
 * - Semantics: Computes 8 short values from a base angle (g_00a68fce) using
 *   two trig-like helpers (fn_40cff0/fn_40d010). For angles base*16,
 *   (base+0x200)*16, (base+0x400)*16, and constant 0x2000 it computes
 *   0x13B - (fn_40cff0(angle)*60 >> 14) and 0x120 - (fn_40d010(angle)*60 >> 14),
 *   storing results to g_00a68fe8..g_00a68ff6.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, plant OK.
 */

extern short g_00a68fce;
extern short g_00a68fe8;
extern short g_00a68fea;
extern short g_00a68fec;
extern short g_00a68fee;
extern short g_00a68ff0;
extern short g_00a68ff2;
extern short g_00a68ff4;
extern short g_00a68ff6;

extern short __fastcall fn_40cff0(int angle);
extern short __fastcall fn_40d010(int angle);

void __fastcall t_413f70(void)
{
    int v;

    v = (int)fn_40cff0((int)g_00a68fce << 4);
    g_00a68fe8 = (short)(0x13B - ((v * 60) >> 14));

    v = (int)fn_40d010((int)g_00a68fce << 4);
    g_00a68fea = (short)(0x120 - ((v * 60) >> 14));

    v = (int)fn_40cff0(((int)g_00a68fce + 0x200) << 4);
    g_00a68fec = (short)(0x13B - ((v * 60) >> 14));

    v = (int)fn_40d010(((int)g_00a68fce + 0x200) << 4);
    g_00a68fee = (short)(0x120 - ((v * 60) >> 14));

    v = (int)fn_40cff0(((int)g_00a68fce + 0x400) << 4);
    g_00a68ff0 = (short)(0x13B - ((v * 60) >> 14));

    v = (int)fn_40d010(((int)g_00a68fce + 0x400) << 4);
    g_00a68ff2 = (short)(0x120 - ((v * 60) >> 14));

    v = (int)fn_40cff0(0x2000);
    g_00a68ff4 = (short)(0x13B - ((v * 60) >> 14));

    v = (int)fn_40d010(0x2000);
    g_00a68ff6 = (short)(0x120 - ((v * 60) >> 14));
}
