/*
 * probes/r_458460/READABLE.c -- Clean C reconstruction of PC.EXE 0x00458460 (7 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458460..0x0045846f (TU 26, .data section, 8 direct callers).
 * - Semantics: Stores the incoming argument's low byte (CL) into the global byte at
 *   0x004c68cf, then returns. The function has no other effect: it reads no memory
 *   and calls nothing (leaf function, no IAT imports, no string references).
 * - Inputs: one byte argument, passed in CL by the __fastcall convention.
 * - Outputs: none (void); the observable effect is the single byte store.
 * - Globals: g_004c68cf -- one unsigned char flag/counter byte written by this
 *   function (declared `extern`, resolved by the build to the absolute address).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 7/7 code bytes, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern unsigned char g_004c68cf;

/* Writes the caller's byte into the global flag and returns. */
void __fastcall t_458460(unsigned char value)
{
    g_004c68cf = value;
}
