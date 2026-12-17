/*
 * probes/r_478e10/READABLE.c -- Clean C reconstruction of 0x00478e10 (27 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00478e10..0x00478e2b (TU 31, GAME).
 * - Semantics: Zeros the first dword of each 0x1C-byte element in a 2000-entry
 *   array at 0x007af390..0x007bce50, then returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (32/32 B, 0 differing), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Entry1C {
    int field0;
    unsigned char pad4[0x18];
} Entry1C; /* sizeof == 0x1C */

extern Entry1C g_007af390[2000];

int __fastcall t_478e10(void)
{
    Entry1C *p;

    for (p = g_007af390; (int)p < (int)&g_007af390[2000]; p++) {
        p->field0 = 0;
    }
    return 1;
}
