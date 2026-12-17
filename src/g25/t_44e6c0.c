/*
 * probes/r_44e6c0/READABLE.c -- Clean C reconstruction of 0x0044e6c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044e6c0..0x0044e6e1 (33 B code, 48 B span with padding)
 * - Semantics: Reads three signed shorts at offsets 0x48, 0x4a, 0x4c from the
 *   first argument, adds 2 to each, and forwards them to fn_44e580 along with
 *   the second argument as the fastcall ecx parameter.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify PLANT OK.
 */

typedef struct S44e6c0 {
    char pad[0x48];
    short f48;
    short f4a;
    short f4c;
} S44e6c0;

extern void __fastcall fn_44e580(void *a, int b, int c, int d);

void __fastcall t_44e6c0(S44e6c0 *a, void *b)
{
    fn_44e580(b, (int)a->f48 + 2, (int)a->f4a + 2, (int)a->f4c + 2);
}
