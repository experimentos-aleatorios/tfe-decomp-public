/*
 * src/g26/t_45a1b0.c -- Clean C reconstruction of 0x0045a1b0 (7 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a1b0..0x0045a1bf (TU 26).
 * - Semantics: reads the 16-bit value at global g_004b5e94 and returns it
 *   (mov ax, [0x004b5e94]; ret; followed by NOP alignment padding).
 * - Global: extern unsigned short g_004b5e94; zero other state, no callees,
 *   no IAT imports, no strings.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B span, 0 differing code bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

extern unsigned short g_004b5e94;

unsigned short __fastcall t_45a1b0(void)
{
    return g_004b5e94;
}
