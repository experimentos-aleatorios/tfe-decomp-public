/*
 * probes/r_42e460/READABLE.c -- Clean C reconstruction of 0x0042e460 (29 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e460..0x0042e47c (TU 14, GAME). Leaf function.
 * - Semantics: Scans an array of 24 structs (stride 0x14 = 20 B) at 0x00a3726c, returning the
 *   index of the first entry whose first short field is zero; returns -1 if none found.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 29/29 B (32 B span), 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry {
    short value;
    char pad[18];
} Entry; /* sizeof == 0x14 */

extern Entry g_00a3726c[24];

int __fastcall t_42e460(void)
{
    int i;
    for (i = 0; i < 24; i++) {
        if (g_00a3726c[i].value == 0)
            return i;
    }
    return -1;
}
