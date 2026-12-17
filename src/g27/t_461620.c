/*
 * probes/r_461620/READABLE.c -- Clean C reconstruction of 0x00461620 (35 B + 13 B align = 48 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00461620..0x00461650 (TU 27, GAME).
 * - Semantics: Allocates a 0x200a80-byte buffer via fn_45ec00(0x200a80),
 *   stores the returned pointer in g_005db3f0, then zero-fills 0x802a0
 *   dwords (0x200a80 bytes) starting at that pointer using rep-stosd.
 *   Returns 1.
 * - Inputs/outputs: no arguments; returns int 1.
 * - Globals: g_005db3f0 (allocated buffer pointer).
 * - Callees: fn_45ec00 (allocator, __fastcall, size in ECX).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void *g_005db3f0;
extern void *__fastcall fn_45ec00(unsigned int size);

int __fastcall t_461620(void)
{
    unsigned int *p;
    unsigned int count;

    p = (unsigned int *)fn_45ec00(0x200a80u);
    g_005db3f0 = p;
    count = 0x802a0u;
    while (count-- != 0) {
        *p++ = 0;
    }
    return 1;
}
