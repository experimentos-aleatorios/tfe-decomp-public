/*
 * probes/r_435db0/READABLE.c -- Clean C reconstruction of 0x00435db0 (41 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00435db0..0x00435dd9 (TU 18, GAME).
 * - Semantics: Clears a word flag at 0x00a68fc4, calls init fn_4124d0 on two
 *   objects (g_00a380c0, g_00a4a058), calls fn_435ac0 and returns !!result
 *   (0 or 1) via neg/sbb/neg idiom.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned short g_00a68fc4;
extern unsigned char g_00a380c0;
extern unsigned char g_00a4a058;

extern void __fastcall fn_4124d0(void *ecx);
extern int __cdecl fn_435ac0(void);

int __fastcall t_435db0(void)
{
    g_00a68fc4 = 0;
    fn_4124d0(&g_00a380c0);
    fn_4124d0(&g_00a4a058);
    return fn_435ac0() != 0;
}
