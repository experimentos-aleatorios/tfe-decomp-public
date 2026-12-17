/*
 * probes/r_434ac0/READABLE.c -- Clean C reconstruction of 0x00434ac0 (66 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00434ac0..0x00434b02 (TU 17, GAME).
 * - Semantics: Scans 8 bytes at offset 0x924 from g_00a31f90. Counts
 *   non-zero bytes (total) and bytes with bit 7 set (active). Returns
 *   (active * 100) / total, or 100 if no non-zero bytes found.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned char *g_00a31f90;

int __fastcall t_434ac0(void)
{
    unsigned char *base;
    int active;
    int total;
    int i;

    base = (unsigned char *)g_00a31f90 + 0x924;
    active = 0;
    total = 0;

    for (i = 0; i < 8; i++) {
        unsigned int val = base[i];
        if (val != 0) {
            total++;
            if (val & 0x80) {
                active++;
            }
        }
    }

    if (total != 0) {
        return (active * 100) / total;
    }

    return 100;
}
