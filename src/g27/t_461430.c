/*
 * probes/r_461430/READABLE.c -- Clean C reconstruction of 0x00461430
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00461430..0x00461450 (TU 27, 27 B code / 32 B span).
 * - Semantics: Zeroes a 32-byte field at offset 0 in each 0x1C-byte struct
 *   element of a global array spanning 0x005db420..0x005e8ee0, then returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct R461430Entry {
    int field0;
    unsigned char pad4[24];
} R461430Entry; /* sizeof == 0x1c */

extern R461430Entry g_005db420[2000];

int __fastcall t_461430(void)
{
    int i;
    for (i = 0; i < 2000; i++) {
        g_005db420[i].field0 = 0;
    }
    return 1;
}
