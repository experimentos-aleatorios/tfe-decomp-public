/*
 * probes/r_474fc0/cand.c -- Clean C reconstruction of 0x00474fc0 (89 B / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00474fc0..0x00475020 (TU 31).
 * - Semantics: Searches a 6-byte-stride range table at g_00a81db0 (count
 *   g_00a81dac). Given arg in ECX (__fastcall), computes x = arg - g_00a81da8
 *   and finds an entry i where x is in [start[i], start[i+1]) and
 *   value[i] < value[i+1]. Returns value[i], or -1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int g_00a81da8;
extern unsigned int g_00a81dac;
extern unsigned char *g_00a81db0;

int __fastcall t_474fc0(unsigned int arg)
{
    unsigned int last;
    unsigned int i;

    arg -= g_00a81da8;
    last = g_00a81dac - 1;
    for (i = 0; i < last; i++) {
        unsigned char *cur = g_00a81db0 + i * 6 + 4;
        unsigned short v;
        if (arg >= *(unsigned int *)(cur - 4)) {
            if (arg < *(unsigned int *)(cur + 2)) {
                v = *(unsigned short *)cur;
                if (v < *(unsigned short *)(cur + 6)) {
                    return *(unsigned short *)(g_00a81db0 + i * 6 + 4);
                }
            }
        }
    }
    return -1;
}
