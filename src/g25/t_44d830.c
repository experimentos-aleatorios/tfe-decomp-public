/*
 * probes/r_44d830/cand.c -- Clean C reconstruction of 0x0044d830 (10 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d830..0x0044d83a (TU 25).
 * - Semantics: Sets byte field at offset 6 of the object pointed to by
 *   g_004b5c58 to 0x0A.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct State44d830 {
    unsigned char pad0[6];
    unsigned char field6;
} State44d830;

extern State44d830 *g_004b5c58;

void __fastcall t_44d830(void)
{
    g_004b5c58->field6 = 0x0A;
}
