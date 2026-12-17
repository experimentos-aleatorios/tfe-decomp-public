/* PORT NOTES:
 * Probe r_435240 - PC.EXE VA 0x00435240
 * Target: 124 B code / 128 B span (TU 18, GAME).
 * __fastcall(ecx=slot) leaf. Clears byte lanes in g_00a37200 stride-4 table.
 */
extern unsigned char g_00a37200[];
extern short g_00a37238;
extern unsigned char g_00a3723c;
extern unsigned char g_00a37246;

void __fastcall t_435240(int slot)
{
    unsigned char v = g_00a37238;
    unsigned char i;
    for (i = v; i < 4; i++) g_00a37200[g_00a37246 + i * 4] = 0;
    if (g_00a3723c < 4) { g_00a3723c++; g_00a37246++; }
    else if (g_00a37246 < 4) g_00a37246++;
    else g_00a37246 = 0;
    for (i = 0; i < 4; i++) g_00a37200[g_00a37246 + i * 4] = 0;
}
