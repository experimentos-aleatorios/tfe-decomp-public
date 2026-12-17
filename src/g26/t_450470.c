/*
 * probes/r_450470/READABLE.c -- Clean C reconstruction of 0x00450470 (21 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00450470..0x00450485 (TU 26, 21 B code / 32 B span).
 * - Semantics: Zeroes a 16-bit field at offset 0 of 64 elements (stride 0x48)
 *   in the global array at 0x00a2c182.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0, relocs=2), lawcheck --strict-code
 *   CLEAN, verify --plant OK.
 */

typedef struct R450470Entry {
    short field0;
    unsigned char pad2[0x46];
} R450470Entry; /* sizeof == 0x48 */

extern R450470Entry g_00a2c182[64];

void __fastcall t_450470(void)
{
    int i;
    for (i = 0; i < 64; i++) {
        g_00a2c182[i].field0 = 0;
    }
}
