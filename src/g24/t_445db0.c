/*
 * probes/r_445db0/READABLE.c -- Clean C reconstruction of PC.EXE @ 0x00445db0 (190 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00445db0..0x00445e70 (TU 24, GAME region), 190 B code
 *   (192 B span incl. trailing padding).
 * - Semantics: one-shot initialiser for the global "data pointer bank".
 *   The context block passed in ECX is the base of a large data area; this
 *   routine publishes 12 derived pointers into a bank of globals, copies two
 *   pointer fields out of the context header, clears the seven state slots of
 *   the bank, and publishes the root of the table block.
 * - Context layout (base-relative offsets):
 *     +0x0070, +0x0074, +0x007c, +0x0080 : small fixed views (globals)
 *     +0x0180                          : view published to g_00a2d814
 *     +0x2060, +0x2068                 : views published to g_00a2d80c / c0
 *     +0x21b0                          : view published to g_00a2d7d0
 *     +0x71d0, +0x71f8                 : views published to g_00a2d804 / cc
 *     +0xeca0                          : view published to g_00a2d808
 *     +0x2184                          : pointer field -> g_00a2d7f4
 *     +0x2188                          : pointer field -> g_00a2d7f0
 *     +0xed40                          : table root -> g_00a2d800
 *   (The +0x2184 field is expressed as "+0xed40 - 0xcbbc" so that the compiler
 *   folds it onto the shared table-root expression, matching the original.)
 * - Globals: 21 dword pointers at 0x00a2d7c0..0x00a2d814 (0x00a2d810 unused),
 *   declared as extern DataPtr with the g_<8hex> naming convention.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 190/190 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

/* Pointer into the game data block owned by the context object. */
typedef unsigned char *DataPtr;

/* Bank of published data pointers (one dword each, 0x00a2d7c0 .. 0x00a2d814). */
extern DataPtr g_00a2d7c0;
extern DataPtr g_00a2d7c4;
extern DataPtr g_00a2d7c8;
extern DataPtr g_00a2d7cc;
extern DataPtr g_00a2d7d0;
extern DataPtr g_00a2d7d4;
extern DataPtr g_00a2d7d8;
extern DataPtr g_00a2d7dc;
extern DataPtr g_00a2d7e0;
extern DataPtr g_00a2d7e4;
extern DataPtr g_00a2d7e8;
extern DataPtr g_00a2d7ec;
extern DataPtr g_00a2d7f0;
extern DataPtr g_00a2d7f4;
extern DataPtr g_00a2d7f8;
extern DataPtr g_00a2d7fc;
extern DataPtr g_00a2d800;
extern DataPtr g_00a2d804;
extern DataPtr g_00a2d808;
extern DataPtr g_00a2d80c;
extern DataPtr g_00a2d814;

void __fastcall t_445db0(unsigned char *base)
{
    /* Publish the fixed-layout views into the context block. */
    g_00a2d804 = base + 0x71d0;
    g_00a2d7d0 = base + 0x21b0;
    g_00a2d808 = base + 0xeca0;
    g_00a2d7cc = base + 0x71f8;
    g_00a2d7e8 = base + 0x70;
    g_00a2d7c4 = base + 0x74;
    g_00a2d7d4 = base + 0x7c;
    g_00a2d7ec = base + 0x80;
    g_00a2d814 = base + 0x180;
    g_00a2d7c0 = base + 0x2068;
    g_00a2d80c = base + 0x2060;

    /* Copy the two pointer fields kept in the context header. */
    g_00a2d7f0 = *(DataPtr *)(base + 0x2188);
    g_00a2d7f4 = *(DataPtr *)(base + 0xed40 - 0xcbbc);

    /* Clear the state slots of the bank. */
    g_00a2d7d8 = 0;
    g_00a2d7dc = 0;
    g_00a2d7e4 = 0;
    g_00a2d7f8 = 0;
    g_00a2d7e0 = 0;
    g_00a2d7fc = 0;

    /* Publish the root of the table block. */
    g_00a2d800 = base + 0xed40;
    g_00a2d7c8 = 0;
}
