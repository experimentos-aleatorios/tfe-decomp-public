/*
 * probes/r_436820/READABLE.c -- Clean C reconstruction of 0x00436820 (47 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00436820..0x00436850 (TU 18, GAME).
 * - Semantics: Scans 16 bit-pairs in a flags dword at g_004b5c58->flags (+0x64).
 *   For each i in [0,16), tests bit i and bit (i+16); returns first i where
 *   either bit is clear, or 16 if all pairs are set.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct FlagsObj {
    unsigned char pad0[0x64];
    unsigned int flags;
} FlagsObj;

extern FlagsObj *g_004b5c58;

int __fastcall t_436820(void)
{
    int i = 0;
    unsigned int flags = g_004b5c58->flags;

    for (; i < 16; i++) {
        if ((flags & (1u << i)) == 0)
            return i;
        if ((flags & (1u << (i + 16))) == 0)
            return i;
    }
    return i;
}
