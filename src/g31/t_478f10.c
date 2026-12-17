/*
 * probes/r_478f10/READABLE.c -- Clean C reconstruction of 0x00478f10
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00478f10..0x00478f30 (32 B, TU 31).
 * - Semantics: If g_007af378 == 1, decrements the first dword of 2000
 *   consecutive 0x1C-byte entries starting at g_007af388.
 * - Globals: g_007af378 (gate flag), g_007af388 (array of 2000 0x1C-byte entries).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry1C {
    int field0;
    char pad4[0x18];
} Entry1C; /* sizeof == 0x1c */

extern int g_007af378;
extern Entry1C g_007af388[2000];

void __fastcall t_478f10(void)
{
    Entry1C *p;
    int count;

    if (g_007af378 == 1) {
        p = g_007af388;
        count = 2000;
        do {
            p->field0--;
            p++;
        } while (--count);
    }
}
