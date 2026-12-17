/*
 * src/g00/t_411190.c -- Clean C reconstruction of 0x00411190 (53 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00411190..0x004111d0 (TU 0, GAME).
 * - Semantics: Sets a state flag g_00a68fc0 to 1 or 2 depending on whether g_00a371d6 < 2;
 *   clears g_00a68fe6, g_00a68fe4, g_00a68fc2; sets field_18 of the object pointed to by
 *   g_004b5c58 to 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct S_4b5c58 {
    unsigned char pad[0x18];
    short field_18;
} S_4b5c58;

extern short g_00a371d6;
extern S_4b5c58 *g_004b5c58;
extern short g_00a68fc0;
extern short g_00a68fe6;
extern short g_00a68fe4;
extern short g_00a68fc2;

void __fastcall t_411190(void)
{
    short v;
    v = (g_00a371d6 < 2) ? 2 : 1;
    g_00a68fc0 = v;
    g_00a68fe6 = 0;
    g_00a68fe4 = 0;
    g_004b5c58->field_18 = 1;
    g_00a68fc2 = 0;
}
