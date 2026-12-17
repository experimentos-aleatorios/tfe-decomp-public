/*
 * src/g11/t_414980.c -- Clean C reconstruction of 0x00414980 (31 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00414980..0x004149a0 (TU 11, GAME).
 * - Semantics: Scans the 432-entry (0x1b0) pointer table g_00a312e4[0..431] for the
 *   first non-null item with item->key (+0x1e) == key; returns that item or NULL.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Item_414980 {
    unsigned char pad[0x1e];
    unsigned short key;
} Item_414980;

extern Item_414980 *g_00a312e4[432];

Item_414980 * __fastcall t_414980(unsigned short key)
{
    int i;
    for (i = 0; i < 432; i++) {
        Item_414980 *e = g_00a312e4[i];
        if (e && e->key == key)
            return e;
    }
    return 0;
}
