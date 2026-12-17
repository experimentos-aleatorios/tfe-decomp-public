/*
 * probes/r_4730f0/READABLE.c -- Clean C reconstruction of PC.EXE 0x004730f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004730f0..0x004730f6 (TU 31, leaf getter, 2 direct callers).
 * - Semantics: Returns a pointer to the global data/object block at VA 0x00a821c0
 *   (a single `mov eax, imm32; ret`). No callees, no IAT imports, no strings.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 6/6 code bytes matched, 0 differing bytes; lawcheck --strict-code CLEAN.
 */

extern const char g_00a821c0[];

const char *__fastcall t_4730f0(void)
{
    return g_00a821c0;
}