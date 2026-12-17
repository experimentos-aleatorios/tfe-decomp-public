/*
 * src/g02/t_4124d0.c -- Clean C reconstruction of 0x004124d0 (33 B + 15 B align = 48 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004124d0..0x00412500 (TU 2, GAME).
 * - Semantics: One-shot init flag at low bit of g_00a68fc4; if not set, sets it and
 *   stores 1 into field at offset 0x18 of the object pointed to by g_004b5c58.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct S_4b5c58 {
    unsigned char pad[0x18];
    unsigned short field_18;
} S_4b5c58;

extern unsigned short g_00a68fc4;
extern S_4b5c58 *g_004b5c58;

void __fastcall t_4124d0(void)
{
    if (!(g_00a68fc4 & 1)) {
        g_00a68fc4 |= 1;
        g_004b5c58->field_18 = 1;
    }
}
