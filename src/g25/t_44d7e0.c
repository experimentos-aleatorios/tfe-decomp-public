/*
 * probes/r_44d7e0/READABLE.c -- Clean C reconstruction of 0x0044d7e0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d7e0..0x0044d810 (42 B code / 48 B span, TU 25).
 * - Semantics: Initializes a flags field at offset 0x64 of the global object
 *   pointed to by g_004b5c58. Sets it to 0, ORs in 0x8026, then ORs in
 *   0x22010000 (final value 0x22018026).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj44d7e0 {
    unsigned char pad0[0x64];
    unsigned int flags64;
} Obj44d7e0;

extern Obj44d7e0 *g_004b5c58;

void __fastcall t_44d7e0(void)
{
    g_004b5c58->flags64 = 0;
    g_004b5c58->flags64 |= 0x8026;
    g_004b5c58->flags64 |= 0x22010000;
}
