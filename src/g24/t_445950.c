/*
 * probes/r_445950/READABLE.c -- Clean C reconstruction of 0x00445950
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00445950 (32 B, TU 24, GAME).
 * - Semantics: Linear scan of 32 entries (stride 0x7C) in g_00a2fbdc;
 *   returns pointer to first entry where field_7A != 0 and field_78 == key,
 *   or NULL if not found.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry445950 {
    unsigned char pad0[0x78];
    unsigned short field_78;
    unsigned short field_7A;
} Entry445950; /* sizeof == 0x7C */

extern Entry445950 g_00a2fbdc[];

void *__fastcall t_445950(unsigned short key)
{
    Entry445950 *p;
    int i;

    p = g_00a2fbdc;
    for (i = 0; i < 32; i++, p++) {
        if (p->field_7A != 0 && p->field_78 == key)
            return p;
    }
    return 0;
}
