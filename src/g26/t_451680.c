/*
 * src/g26/t_451680.c -- Clean C reconstruction of 0x00451680
 * (game exe VA 0x00451680..0x00451700, 122 B code / 128 B span, TU 26, GAME).
 *
 * PORT NOTES:
 * - __fastcall leaf: scans paired bit flags (bit i and bit i+16) in
 *   g_004b5c58->flags64 for i = 0..15, returning 1 on the first unmatched pair
 *   when both bits are 0, or on indices {0, 1, 2, 5, 9, 13}, or i == 15 with
 *   high bit clear; returns 0 otherwise.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (128/128 B span, differing=0, relocs=1 exact),
 *   lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj451680 {
    unsigned char pad[0x64];
    unsigned int flags64;
} Obj451680;

extern Obj451680 *g_004b5c58;

unsigned char __fastcall t_451680(void)
{
    unsigned int flags = g_004b5c58->flags64;
    unsigned int low = flags & 1u;
    unsigned int high = flags & 0x10000u;
    int i = 0;
    for (;;) {
        if (low == 0 || high == 0) break;
        i++;
        if (i == 16) return 0;
        low = flags & (1u << i);
        high = flags & (1u << (i + 16));
    }
    if (low == 0 && high == 0) return 1;
    if (i == 0 || i == 1 || i == 2 || i == 5 || i == 9 || i == 13) return 1;
    if (i == 15 && high == 0) return 1;
    return 0;
}
