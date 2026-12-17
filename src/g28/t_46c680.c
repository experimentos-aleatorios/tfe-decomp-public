/*
 * probes/r_46c680/READABLE.c -- Clean C reconstruction of 0x0046c680
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c680 (TU 28, GAME).
 * - Semantics: If the 16-bit counter g_0079f000 has reached 16, return.
 *   Otherwise read the counter as a dword masked to 16 bits as the array
 *   index, increment the 16-bit counter, and store the 16-bit argument into
 *   g_0079eee0[index].
 * - Globals: g_0079f000 (unsigned short counter), g_0079eee0 (unsigned short
 *   array/buffer).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (0 differing bytes), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

extern unsigned short g_0079f000;
extern unsigned short g_0079eee0[];

void __fastcall t_46c680(unsigned short value)
{
    unsigned int idx;

    if (g_0079f000 == 16)
        return;

    idx = *(unsigned int *)&g_0079f000 & 0xFFFFu;
    g_0079f000 = (unsigned short)(g_0079f000 + 1);
    g_0079eee0[idx] = value;
}
