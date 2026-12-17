/*
 * probes/r_435a90/READABLE.c -- Clean C reconstruction of 0x00435a90 (39 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00435a90..0x00435ab7 (TU 18).
 * - Semantics: Adds 0xED18 to ecx (this-like pointer), tests flags 0x300000 at
 *   *g_004b5c58; if set, loads word g_00a371e0 and dword g_00a2d7e8 and calls
 *   fn_4359d0(this, g_00a2d7e8, g_00a371e0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (39/39 B, 0 differing), verify.py PLANT OK,
 *   lawcheck --strict-code CLEAN.
 */

extern unsigned int *g_004b5c58;
extern unsigned short g_00a371e0;
extern unsigned int g_00a2d7e8;
extern void __fastcall fn_4359d0(void *this, unsigned int a, unsigned short b);

void __fastcall t_435a90(void *this)
{
    unsigned char *p = (unsigned char *)this + 0xED18;
    if (*g_004b5c58 & 0x300000) {
        fn_4359d0(p, g_00a2d7e8, g_00a371e0);
    }
}