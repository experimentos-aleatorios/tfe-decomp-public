/*
 * src/g00/t_42c140.c -- Clean C reconstruction of 0x0042c140 (21 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042c140..0x0042c160 (TU 14, GAME).
 * - Semantics: Clears the unsigned short `flag` field of each of the 8 records in
 *   the global array at 0x00a37d80. Each Rec has stride 0x64 (100 B), with `flag`
 *   at offset 0x62 inside the record. The compiler strengths the loop into a raw
 *   pointer stepping from 0x00a37de2 to 0x00a38102 in 0x64-byte increments.
 * - Inputs/outputs: none (void __fastcall); the side effect is zeroing the 8 flags.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Rec {
    unsigned char pad[0x62];
    unsigned short flag;
} Rec; /* sizeof == 0x64 */

extern Rec g_00a37d80[8];

void __fastcall t_42c140(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        g_00a37d80[i].flag = 0;
    }
}
