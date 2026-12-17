/*
 * probes/r_44e270/cand.c -- Clean C reconstruction of 0x0044e270 (145 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044e270..0x0044e310 (TU 25, GAME).
 * - Semantics: Searches a 32-entry DWORD table at 0x00a2d3e0 for a free/usable
 *   slot (entry where (v&0x1ff)==0x100 or (v&0x7f0000)>0x300000 is skipped).
 *   On found slot: increments the low 9-bit count if high field == 0x300000,
 *   else adds 0x100000; stores back; returns an encoded handle from index and
 *   entry fields. Returns -1 if no slot. Early return if arg != 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int g_00a2d3e0[32];

int __fastcall t_44e270(int arg)
{
    int i;
    unsigned int v;

    if (arg == 0) {
        for (i = 0; (unsigned int)i < 32u; i++) {
            v = g_00a2d3e0[i];
            if ((v & 0x1ff) != 0x100 && (v & 0x7f0000) <= 0x300000) {
                unsigned int slot;
                unsigned int r;

                if ((v & 0x7f0000) == 0x300000) {
                    slot = (g_00a2d3e0[i] & 0x1ff) + 1;
                } else {
                    slot = g_00a2d3e0[i] + 0x100000;
                }
                g_00a2d3e0[i] = slot;

                r = (unsigned int)i;
                r = ((r & 0x10) + ((r & 0xf) << 18)) << 4;
                r += v & 0xff;
                r += v & 0x3f0000;
                return (int)r;
            }
        }

        return -1;
    }
}
