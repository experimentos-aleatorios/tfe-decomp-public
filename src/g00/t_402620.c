/*
 * src/g00/t_402620.c -- Clean C reconstruction of 0x00402620 (25 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00402620..0x0040263f (TU 0, GAME region).
 * - Semantics: Indexes a table of 0x80-byte records at 0x00a6aba8 using the
 *   low byte of the fastcall ECX argument (x & 0xff, scaled by 0x80 via shl 7),
 *   returning the 32-bit value in the first field of the selected record.
 *   The compiler materializes the char argument by spilling CL to the stack
 *   and reloading/masking it, reproducing the target's push/mov/and sequence.
 * - Input: unsigned char x (passed in CL under __fastcall).
 * - Output: 32-bit value from g_00a6aba8[x].val.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing code bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct S_402620 {
    int val;
    unsigned char pad[124];
} S_402620; /* sizeof == 0x80 */

extern S_402620 g_00a6aba8[];

unsigned int __fastcall t_402620(unsigned char x)
{
    return (unsigned int)g_00a6aba8[x].val;
}
