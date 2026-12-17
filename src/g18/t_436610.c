/*
 * src/g18/t_436610.c -- Clean C reconstruction of 0x00436610 (429 B + 3 B align = 432 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00436610..0x004367bc (TU 18, GAME region).
 * - Input: none (void __fastcall); reads the global context flags word g_004b5c58.
 * - Semantics: when bit 0x10 of the context flags is set, reset the draw modes
 *   (fn_457140/fn_458470) and the two 0x845 tint cells (fn_454cf0), clear the
 *   0x10 flag, then re-base the four scroll offsets (0xa69000/04/0c/10) and the
 *   two camera windows (0xa5c7b8/bc) by the "base minus current" delta
 *   (g_004c6538 - 0xa68ffc). The camera is then refreshed (fn_45e8a0,
 *   0xa5c7e0, 0xa68ff8) and a redraw is triggered (fn_410d50, fn_444d40).
 *   Finally the four smoothed control words (0x4c6550/4c/48/44) are stepped
 *   toward g_004c6554 with the integer ramps /60*60, /6*6, /2*2 and /2*2.
 * - Globals: g_004b5c58 (context pointer), 0x4c6538..0x4c6560 (camera/scroll
 *   state), 0xa68ff8..0xa69010 (screen offsets), 0xa5c7b8..0xa5c7e4 (windows),
 *   0xa38130 / 0xa4a0c8 (tint cells).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 432 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

struct GameCtx {
    unsigned int flags; /* bit 0x10 = reset requested, bit 0x03 = mode flag */
};

extern struct GameCtx *g_004b5c58;

/* Camera / scroll state. */
extern int g_004c6538;
extern int g_004c6540;
extern int g_004c6544;
extern int g_004c6548;
extern int g_004c654c;
extern int g_004c6550;
extern int g_004c6554;
extern int g_004c6560;

/* Screen offsets and camera windows. */
extern int g_00a68ff8;
extern int g_00a68ffc;
extern int g_00a69000;
extern int g_00a69004;
extern int g_00a6900c;
extern int g_00a69010;
extern int g_00a5c7b8;
extern int g_00a5c7bc;
extern int g_00a5c7e0;
extern int g_00a5c7e4;

/* Tint cells cleared to 0x845. */
extern int g_00a38130;
extern int g_00a4a0c8;

extern void __fastcall fn_457140(int mode);
extern void __fastcall fn_458470(int mode);
extern void __fastcall fn_44f640(int a, int b, int c);
extern void __fastcall fn_454cf0(int *cell, int value);
extern int __fastcall fn_45e8a0(void);
extern void __fastcall fn_410d50(int mode);
extern void __fastcall fn_444d40(int value);

void __fastcall t_436610(void)
{
    int pos;

    if (!(g_004b5c58->flags & 0x10))
        return;

    /* Reset the draw state and the two tint cells. */
    fn_457140(0);
    fn_458470(2);
    fn_44f640(0, g_004b5c58->flags & 8, 0);
    fn_454cf0(&g_00a38130, 0x845);
    fn_454cf0(&g_00a4a0c8, 0x845);

    g_004b5c58->flags &= 0xcfffffef;

    /* Re-base the scrolling offsets on the base/current position delta. */
    g_00a69000 = g_00a69000 + (g_004c6538 - g_00a68ffc);
    g_00a69004 = g_00a69004 + (g_004c6538 - g_00a68ffc);
    if (g_00a6900c != 0)
        g_00a6900c = g_00a6900c + (g_004c6538 - g_00a68ffc);
    g_00a69010 = g_00a69010 + (g_004c6538 - g_00a68ffc);

    /* Refresh the camera and redraw. */
    pos = fn_45e8a0();
    g_00a5c7e0 = g_00a5c7e0 + (pos - g_00a5c7e4);
    g_00a68ff8 = g_004c6540;

    g_00a5c7b8 = g_00a5c7b8 + (g_004c6538 - g_00a68ffc);
    g_00a5c7bc = g_00a5c7bc + (g_004c6538 - g_00a68ffc);

    fn_410d50(g_004c6560);
    fn_444d40(g_00a68ffc);

    /* Step the smoothed control values toward the target. */
    g_004c6550 += (g_004c6554 - g_004c6550) / 60 * 60;
    g_004c654c += (g_004c6554 - g_004c654c) / 6 * 6;
    g_004c6548 += (g_004c6554 - g_004c6548) / 2 * 2;
    g_004c6544 += (g_004c6554 - g_004c6544) / 2 * 2;
}
