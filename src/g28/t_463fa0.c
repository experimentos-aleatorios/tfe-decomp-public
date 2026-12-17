/*
 * probes/r_463fa0/READABLE.c -- Clean C reconstruction of 0x00463fa0 (40 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00463fa0 (TU 28, GAME).
 * - Semantics: Thin wrapper around fn_45c4d0. Forwards fastcall ecx/edx and
 *   stack arg, passes globals g_005e96e8->field_30c and g_005e9c98, pushes
 *   trailing 0, then returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 40/40 code bytes, 48/48 span bytes, 0 differing, lawcheck
 *   --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct G5e96e8 {
    unsigned char pad0[0x30c];
    void *field_30c;
} G5e96e8;

extern G5e96e8 *g_005e96e8;
extern void *g_005e9c98;
extern int __fastcall fn_45c4d0(void *a, void *b, void *c, void *d, int e, int f);

int __fastcall t_463fa0(void *ecx, void *edx, int arg)
{
    fn_45c4d0(g_005e96e8->field_30c, g_005e9c98, ecx, edx, arg, 0);
    return 1;
}
