/*
 * probes/r_44db90/READABLE.c -- Clean C reconstruction of 0x0044db90
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044db90..0x0044dc20 (139 B code / 144 B span, TU 25).
 * - Semantics: Checks a 4-byte tag table for "ALAN" (bytes 'A','L','A','N')
 *   at the current index g_004c6530 in table g_004c652c. If found, calls
 *   fn_44db70() and returns 1. Otherwise, if flag 0x200000 is clear in
 *   *g_004b5c58, scans up to 10 entries from the current position for "ALAN";
 *   on match sets the flag, writes g_00a371e0=30 and g_00a371a4=5, returns 1.
 *   Returns 0 if flag already set or no match found. Returns 1 if table is NULL.
 * - Globals: g_004c652c (tag table base), g_004c6530 (current index),
 *   g_004b5c58 (flags pointer), g_00a371e0 (short), g_00a371a4 (int).
 * - Callee: fn_44db70() at 0x0044db70.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */
extern unsigned char *g_004c652c;
extern int g_004c6530;
extern unsigned int *g_004b5c58;
extern short g_00a371e0;
extern int g_00a371a4;

extern void __fastcall fn_44db70(void);

int __fastcall t_44db90(void)
{
    unsigned char *eax;
    unsigned int *esi;
    unsigned int edx;
    int ecx;

    eax = g_004c652c;
    if (eax != 0) {
        eax = eax + g_004c6530 * 4;
        if (*(short *)eax == 0x4c41 && eax[2] == 0x41 && eax[3] == 0x4e) {
            fn_44db70();
            return 1;
        }

        esi = g_004b5c58;
        edx = *esi;
        if ((edx & 0x200000) == 0) {
            ecx = 0;
            while (ecx < 10) {
                if (*(short *)eax == 0x4c41 && eax[2] == 0x41 && eax[3] == 0x4e) {
                    *esi = edx | 0x200000;
                    g_00a371e0 = 30;
                    g_00a371a4 = 5;
                    goto ret1;
                }
                ecx++;
                eax += 4;
            }
        }
        return 0;
    }
ret1:
    return 1;
}
