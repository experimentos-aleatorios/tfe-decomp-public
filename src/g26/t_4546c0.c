/*
 * READABLE.c - 0x004546c0 (TU 26, GAME)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004546c0..0x004546f0 (37 B code / 48 B span incl. padding).
 * - Semantics: Initializes g_004c68a8 to -1, then clears two parallel int arrays
 *   g_004c6588[0..198 step 2] and g_004c658c[0..198 step 2] (100 entries, stride 8 bytes,
 *   total 0x320 bytes) to zero. The loop uses a byte offset i incremented by 8, comparing
 *   against 0x320, storing 0 at base+offset for each array.
 * - Globals: g_004c6588/g_004c658c are parallel arrays (base addresses 0x4c6588/0x4c658c).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */
extern int g_004c6588[];
extern int g_004c658c[];
extern int g_004c68a8;

void __fastcall t_4546c0(void)
{
    int i;

    g_004c68a8 = -1;
    for (i = 0; i < 200; i += 2) {
        g_004c658c[i] = 0;
        g_004c6588[i] = 0;
    }
}
