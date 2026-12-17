/*
 * probes/r_4141c0/cand.c -- Clean C reconstruction of 0x004141c0 (39 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004141c0..0x004141e7 (TU 11, GAME).
 * - Semantics: Scans a word array at g_004b5c58[6 + i] (byte offset 0x18 + i*2)
 *   for indices [i, hi]; returns 1 if any word is non-zero, else 0.
 *   Returns 0 immediately if i > hi.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int *g_004b5c58;

int __fastcall t_4141c0(int i, int hi)
{
    unsigned short *p;

    if (i > hi) {
        return 0;
    }

    p = (unsigned short *)((char *)g_004b5c58 + 0x18) + i;
    while (i <= hi) {
        if (*p != 0) {
            return 1;
        }
        i++;
        p++;
    }

    return 0;
}
