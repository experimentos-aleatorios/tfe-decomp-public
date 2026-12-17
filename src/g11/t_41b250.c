/*
 * probes/r_41b250/READABLE.c -- Clean C reconstruction of 0x0041b250 (32 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041b250..0x0041b270 (TU 11, GAME).
 * - Semantics: Allocates a 0x80-byte stack buffer, calls fn_45a0b0(buf, 0x80), returns
 *   nonzero iff that call returns nonzero (setne).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

extern int __fastcall fn_45a0b0(void *buf, int size);

unsigned char __fastcall t_41b250(void)
{
    char buf[0x80];
    if (fn_45a0b0(buf, 0x80))
        return 1;
    return 0;
}
