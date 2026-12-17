/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00406150 (r_406150), GAME/TU0, 344 B code / 352 B span.
 * - Semantics: Reads the command byte g_004b5c58[0x60], decrements it and
 *   dispatches through a byte-indexed jump table (valid range 1..0x60) to the
 *   movie / tutorial UI actions: enter/exit a menu (ids 0x10, 0x11), run the
 *   menu action returned by fn_405fd0, sweep menu ids 0..0x14, play
 *   "MOVIES\\TUTORIAL.TIM" inside a 0x1e0 x 0x100 window, and two plain menu
 *   calls (ids 0x12, 0x13).  Values outside 1..0x60 do nothing.
 * - Inputs:  g_004b5c58[0x60] -- command byte.
 * - Outputs: none directly; all effects come from the callees below.
 * - Globals: g_004b5c58 (byte pointer), g_004ae60c = "MOVIES\\TUTORIAL.TIM".
 * - Structs:  MovieRect { short x, y, w, h } -- 8 B rect handed to fn_458330.
 * - Callees: fn_405ef0, fn_405fd0, fn_406020, fn_457140, fn_458330.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 352/352 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef unsigned char u8;

typedef struct MovieRect {
    short x;
    short y;
    short w;
    short h;
} MovieRect;

extern u8 *g_004b5c58;
extern const char g_004ae60c[];

extern void __fastcall fn_405ef0(const char *path, int a, int b);
extern int __fastcall fn_405fd0(void);
extern u8 __fastcall fn_406020(int id);
extern void __fastcall fn_457140(int a);
extern void __fastcall fn_458330(MovieRect *rc, int a, int b);

void __fastcall t_406150(void)
{
    unsigned int cmd;

    cmd = g_004b5c58[0x60];
    cmd--;

    if (cmd > 0x5Fu) {
        return;
    }

    switch (cmd) {
    case 0:                              /* enter menu: 0x10 opens, 0x11 closes */
        if (fn_406020(0x10) != 0) {
            fn_406020(0x11);
        }
        break;

    case 1:                              /* run the currently selected action */
        fn_406020(fn_405fd0());
        break;

    case 2:                              /* sweep every menu id 0..0x14 */
    {
        int i;
        for (i = 0; i < 0x15; i++) {
            fn_406020(i);
        }
        break;
    }

    case 0x3f:                           /* plain menu call, id 0x12 */
        fn_406020(0x12);
        break;

    case 0x5f:                           /* plain menu call, id 0x13 */
        fn_406020(0x13);
        break;

    case 3:                              /* play the tutorial movie */
    {
        MovieRect rc;
        fn_405ef0(g_004ae60c, 0, 0);
        rc.x = 0;
        rc.y = 0;
        rc.w = 0x1e0;
        rc.h = 0x100;
        fn_458330(&rc, 0, 0x100);
        fn_457140(0);
        fn_406020(0x14);
        break;
    }

    default:
        break;
    }
}
