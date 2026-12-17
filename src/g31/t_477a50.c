/*
 * probes/r_477a50/READABLE.c -- Clean C reconstruction of 0x00477a50
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00477a50 (TU 31, GAME).
 * - Semantics: Zeroes the first dword of 2000 entries (stride 0x1c) in a
 *   global array at 0x007a18b0..0x007af370, then returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 27/32 B (code/span), 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Entry477a50 {
    int field0;
    char pad[0x18];
} Entry477a50; /* sizeof == 0x1c */

extern Entry477a50 g_007a18b0[2000];

int __fastcall t_477a50(void)
{
    int i;
    for (i = 0; i < 2000; i++) {
        g_007a18b0[i].field0 = 0;
    }
    return 1;
}
