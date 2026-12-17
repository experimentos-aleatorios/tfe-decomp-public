/*
 * probes/r_493a60/READABLE.c -- Clean C reconstruction of 0x00493a60 (33 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493a60..0x00493a81 (TU 100, 33 B code + 15 B padding = 48 B span).
 * - Semantics: __fastcall(ecx=this, edx=word_val). Splits a 16-bit value into high and low
 *   bytes, calling fn_493a00 twice: first with the high byte, then with the low byte.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __fastcall fn_493a00(void *self, unsigned int byteVal);

void __fastcall t_493a60(void *self, unsigned int val)
{
    fn_493a00(self, (val >> 8) & 0xFF);
    fn_493a00(self, val & 0xFF);
}
