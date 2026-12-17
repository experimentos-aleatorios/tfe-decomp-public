/*
 * probes/r_418d30/cand.c -- Clean C reconstruction of 0x00418d30 (73 B + 7 B align = 80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00418d30..0x00418d80 (TU 11, GAME).
 * - Semantics: Scans 24 12-byte trigger entries at 0x00a366dc..0x00a367fc.
 *   Entry layout relative to flags dword: [word param, short idx, dword flags, int arg4].
 *   If flags bit 6 (0x40) is set, calls fn_42e850(&g_00a37774[idx*12], param,
 *   (int16)(flags>>16), (flags>>8)&0xFF, arg4) and clears bit 6 on success.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - BREAKTHROUGH: Load param/idx as a single dword from p-4, then sar>>16 for idx
 *   and mov dx,[p-4] for param; use xor edx,edx/mov dl,ah for (flags>>8)&0xFF to
 *   match target register reuse. Index g_00a37774 by 12-byte stride (idx*3*4).
 */

#include <stddef.h>

typedef struct SlotEntry {
    char pad[12];
} SlotEntry;

extern SlotEntry g_00a37774[];

extern int g_00a366dc;

extern int __fastcall fn_42e850(void *entry, unsigned short param, int arg2, int arg3, int arg4);

void __fastcall t_418d30(void)
{
    unsigned char *p;

    for (p = (unsigned char *)&g_00a366dc + 4; (int)p < (int)((unsigned char *)&g_00a366dc + 0x124); p += 12) {
        unsigned int fw;

        fw = *(unsigned int *)p;
        if (fw & 0x40) {
            int f8;
            int arg3;
            int arg2;
            int w;
            unsigned short param;

            f8 = *(int *)(p + 4);
            arg3 = 0;
            arg3 = (fw >> 8) & 0xFF;
            arg2 = (int)fw >> 16;

            w = *(int *)(p - 4);
            param = *(unsigned short *)(p - 4);

            if (fn_42e850(&g_00a37774[w >> 16], param, arg2, arg3, f8)) {
                fw = *(unsigned int *)p;
                fw &= 0xFFFFFFBF;
                *(unsigned int *)p = fw;
            }
        }
    }
}
