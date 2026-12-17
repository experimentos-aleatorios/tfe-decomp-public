/*
 * probes/r_435950/READABLE.c -- Clean C reconstruction of 0x00435950
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00435950..0x004359d0 (120 B code / 128 B span, TU 18).
 * - Semantics: Reads fade flags from *g_004b5c58. If bit 0x100000 is set,
 *   calls fn_435900(); when word counter g_00a371e0 reaches 30, clears the
 *   0x100000 bit and returns 0, otherwise increments the counter and returns 0.
 *   If bit 0x200000 is set, calls fn_435900(); when g_00a371e0 reaches 0,
 *   clears g_004c64a8, clears the 0x200000 bit, and returns 1, otherwise
 *   decrements the counter and returns 0. Returns 0 if no handled flag is set.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 120/120 B code, 128 B span, 0 differing bytes, lawcheck
 *   --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern unsigned int *g_004b5c58;
extern short g_00a371e0;
extern int g_004c64a8;
extern void __fastcall fn_435900(void);

int __fastcall t_435950(void)
{
    unsigned int flags = *g_004b5c58;

    if (flags & 0x100000) {
        fn_435900();
        if (g_00a371e0 == 30) {
            *g_004b5c58 &= ~0x100000u;
            return 0;
        }
        g_00a371e0++;
        return 0;
    }

    if (flags & 0x200000) {
        fn_435900();
        if (g_00a371e0 == 0) {
            g_004c64a8 = 0;
            *g_004b5c58 &= ~0x200000u;
            return 1;
        }
        g_00a371e0--;
    }

    return 0;
}
