/*
 * t_46e870 -- PC.EXE VA 0x0046e870 (72 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046e870..0x0046e8c0 (TU 30, GAME).
 * - Semantics: Clamps three int arguments to [0, 16] and stores them to
 *   globals g_007a033c, g_007a0340, g_007a0344. __fastcall(ecx=a, edx=b,
 *   stack=c); stores in order c, b, a.
 * - Globals: g_007a033c, g_007a0340, g_007a0344 (int).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern int g_007a033c;
extern int g_007a0340;
extern int g_007a0344;

void __fastcall t_46e870(int a, int b, int c)
{
    if (a < 0) a = 0;
    if (a > 16) a = 16;
    if (b < 0) b = 0;
    if (b > 16) b = 16;
    if (c < 0) c = 0;
    if (c > 16) c = 16;
    g_007a033c = c;
    g_007a0340 = b;
    g_007a0344 = a;
}
