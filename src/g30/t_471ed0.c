/*
 * src/game/t_471ed0.c -- Clean C reconstruction of 0x00471ed0
 *                        (174 B code / 176 B span, GAME / TU 30)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471ed0..0x00471f7f.
 * - Signature: void __fastcall t_471ed0(int left, int top, int right, int bottom)
 *   -- left arrives in ECX, top in EDX, right/bottom on the stack (ret $0x8).
 * - Semantics: Publishes the requested mouse confinement rectangle into the
 *   global mouse range block at 0x007a09f0 (left/top/right/bottom, stride 4),
 *   then validates that rectangle against the extents of the active display.
 *   Windowed/desktop extents are the g_00a86134 (width) / g_00a86138 (height)
 *   pair; full screen extents come from the mode descriptor at g_00a86160
 *   (+0x04 width, +0x08 height).  An oversized rectangle (right > width or
 *   bottom > height) raises a severity-8 trace through fn_45b2b0 with the
 *   matching "Windows Screen" / "Full Screen" message plus the four range
 *   values and the two extents as varargs.  The routine returns without
 *   checking when g_00a866dc is set (range handling disabled) or when no full
 *   screen mode descriptor is installed.
 * - Mode dispatch: the windowed branch runs when
 *   (g_00a866c8 && !g_00a866c4) || g_00a866c4 == 0x100, i.e. a window is
 *   present with no explicit mode, or the mode is the desktop-sized 0x100.
 * - Globals typed as structs (MouseRange / FullScreenMode) instead of raw
 *   addresses; strings referenced as extern const char arrays so .data stays
 *   byte-identical.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: built=176 B, differing=0, relocs=14, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct MouseRange {
    int left;    /* +0x00 */
    int top;     /* +0x04 */
    int right;   /* +0x08 */
    int bottom;  /* +0x0c */
} MouseRange; /* sizeof == 0x10 */

typedef struct FullScreenMode {
    int pad0;    /* +0x00 */
    int width;   /* +0x04 */
    int height;  /* +0x08 */
} FullScreenMode; /* sizeof == 0x0c */

extern int g_00a866dc;             /* != 0: mouse range handling disabled */
extern int g_00a866c8;             /* active window handle / windowed flag */
extern int g_00a866c4;             /* active screen mode (0x100 == desktop) */
extern int g_00a86134;             /* windowed screen width */
extern int g_00a86138;             /* windowed screen height */
extern FullScreenMode *g_00a86160; /* full screen mode descriptor */

extern MouseRange g_007a09f0;      /* published mouse confinement rectangle */

extern const char g_004b9934[];    /* 'Cannot set mouse range ... Windows Screen %dx%d' */
extern const char g_004b98f8[];    /* 'Cannot set mouse range ... Full Screen %dx%d' */

extern void __cdecl fn_45b2b0(int level, const char *fmt, ...);

void __fastcall t_471ed0(int left, int top, int right, int bottom)
{
    if (g_00a866dc)
        return;

    g_007a09f0.left = left;
    g_007a09f0.top = top;
    g_007a09f0.right = right;
    g_007a09f0.bottom = bottom;

    if ((g_00a866c8 && !g_00a866c4) || g_00a866c4 == 0x100) {
        int width = g_00a86134;
        int height = g_00a86138;

        if (right > width || bottom > height)
            fn_45b2b0(8, g_004b9934, left, top, right, bottom, width, height);
    } else {
        FullScreenMode *mode = g_00a86160;

        if (mode == 0)
            return;

        if (right > mode->width || bottom > mode->height)
            fn_45b2b0(8, g_004b98f8, left, top, right, bottom,
                      mode->width, mode->height);
    }
}
