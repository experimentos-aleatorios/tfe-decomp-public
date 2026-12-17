/*
 * probes/r_41b2a0/READABLE.c -- Clean C reconstruction of 0x0041b2a0 (5 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041b2a0..0x0041b2b0 (TU 11, leaf function).
 * - Semantics: Returns 1 (AL=1) and pops 8 bytes of arguments (ret $0x8).
 *   __fastcall convention: two args in ECX/EDX, remaining on stack; MSVC fastcall
 *   ret $0x8 cleans the 8 bytes of stack args. Signature chosen so compiler
 *   emits matching ret imm16; returns unsigned char (AL).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

unsigned char __fastcall t_41b2a0(int a, int b, int c, int d)
{
    return 1;
}
