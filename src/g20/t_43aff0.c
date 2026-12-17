/*
 * probes/r_43aff0/READABLE.c -- Clean C reconstruction of 0x0043aff0 (31 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0043aff0..0x0043b00f (TU 20, GAME).
 * - Semantics: For each index i in [0, g_004c6498), calls fn_0043da60(i).
 *   The bound at 0x004c6498 is reloaded after each call, matching the disassembly.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern unsigned int g_004c6498;
extern void __fastcall fn_0043da60(unsigned int index);

void __fastcall t_43aff0(void)
{
    unsigned int i;

    for (i = 0; i < g_004c6498; i++) {
        fn_0043da60(i);
    }
}
