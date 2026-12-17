/*
 * cand.c -- Clean C reconstruction of 0x00471e70 (52 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471e70..0x00471eb0 (TU 30, GAME).
 */

extern int g_00a86738;
extern int g_00a824c4;
extern int g_00a824c8;
extern int g_00a824cc;
extern int g_00a824d0;

extern void __fastcall fn_471ed0(int left, int top, int right, int bottom);

void __fastcall t_471e70(int a, int b, int c, int d)
{
    if (g_00a86738 != 0) {
        g_00a824cc = a;
        g_00a824d0 = c;
        g_00a824c4 = b;
        g_00a824c8 = d;
        fn_471ed0(a, b, c, d);
    }
}
