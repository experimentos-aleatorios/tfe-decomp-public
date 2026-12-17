/*
 * src/game/t_435c70.c -- Clean C reconstruction of 0x00435c70 (176 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00435c70..0x00435d20 (TU 18 / GAME), 176 B code,
 *   176 B span; 2 direct callers; no IAT imports, no string literals.
 * - Signature: __fastcall, first arg in ECX, second arg in EDX, returns int
 *   (1 on success, 0 when neither probe succeeds).
 * - Semantics:
 *   1. Clears a group of bits in the shared flag word reached through
 *      g_004b5c58 (mask 0xffce35f8), then sets bit 0 of the same word.
 *   2. Runs the level/view setup helper fn_422b50 with the 0x140 x 0xf0
 *      geometry and the 0xfa index, plus the 0xa380c0 palette/resource block.
 *   3. Stores the incoming id (second argument) into the 16-bit slot
 *      g_00a371d6 and clears the status byte g_004c6418.
 *   4. Runs the follow-up helpers fn_422a80 (same geometry/index pair),
 *      fn_422bb0, fn_422c00 and fn_44e1b0, and raises the g_00a365a0 flag.
 *   5. Probes fn_435d20(first argument) and then fn_435db0(); on either
 *      success it calls the cleanup helper fn_435860() and returns 1,
 *      otherwise it returns 0.
 * - Globals: g_004b5c58 (int * flag word), g_00a371d6 (short id),
 *   g_004c6418 (char status), g_00a365a0 (int flag).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int *g_004b5c58;
extern short g_00a371d6;
extern char g_004c6418;
extern int g_00a365a0;

extern void __fastcall fn_422b50(int a, int b, int c, int d, int e, int f, int g, int h);
extern void __fastcall fn_422a80(int a, int b, int c);
extern void __fastcall fn_422bb0(void);
extern void __fastcall fn_422c00(void);
extern void __fastcall fn_44e1b0(void);
extern int  __fastcall fn_435d20(int a);
extern void __fastcall fn_435860(void);
extern int  __fastcall fn_435db0(void);

int __fastcall t_435c70(int a, int b)
{
    *g_004b5c58 &= 0xffce35f8;
    *g_004b5c58 |= 1;
    fn_422b50(0x140, 0xf0, 0, 0xfa, 0, 0, 0, 0xa380c0);
    g_00a371d6 = (short)b;
    g_004c6418 = 0;
    fn_422a80(0x140, 0xf0, 0xfa);
    fn_422bb0();
    fn_422c00();
    fn_44e1b0();
    g_00a365a0 = 1;

    if (fn_435d20(a)) {
        fn_435860();
        return 1;
    }
    if (fn_435db0()) {
        fn_435860();
        return 1;
    }
    return 0;
}
