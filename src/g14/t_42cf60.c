/*
 * probes/r_42cf60/READABLE.c -- Clean C reconstruction of 0x0042cf60 (28 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042cf60..0x0042cf80 (TU 14, GAME).
 * - Semantics: Walks 8 consecutive 4-byte slots starting at g_00a380a0; for each slot whose
 *   leading signed 16-bit value equals the fastcall argument (ecx), zeroes that 16-bit value.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 28/28 B code, 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct Slot42cf60 {
    short value;
    short pad;
} Slot42cf60; /* sizeof == 0x4 */

extern Slot42cf60 g_00a380a0[8];

void __fastcall t_42cf60(int value)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (g_00a380a0[i].value == value)
            g_00a380a0[i].value = 0;
    }
}
