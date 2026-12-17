/*
 * probes/r_46e8c0/READABLE.c -- Clean C reconstruction of 0x0046e8c0 (201 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046e8c0..0x0046e989 (TU 30).
 * - Semantics: Allocates and zero-initializes 6 buffers of 0x12e00 bytes
 *   (0x4b00 dwords) via allocator fn_45ec10(g_00a83cf4, 0x12e00), storing
 *   pointers in globals g_00a84154, g_00a844ec, g_00a8416c, g_00a8414c,
 *   g_00a84490, g_00a84160. Each buffer is cleared with rep stosd.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (208/208 B span, 201 B code, differing=0),
 *   lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

extern void *g_00a83cf4;
extern unsigned int *g_00a84154;
extern unsigned int *g_00a844ec;
extern unsigned int *g_00a8416c;
extern unsigned int *g_00a8414c;
extern unsigned int *g_00a84490;
extern unsigned int *g_00a84160;

extern void * __fastcall fn_45ec10(void *ctx, unsigned int size);

void __fastcall t_46e8c0(void)
{
    unsigned int *p;
    unsigned int i;

    p = (unsigned int *)fn_45ec10(g_00a83cf4, 0x12e00);
    g_00a84154 = p;
    for (i = 0x4b00; i != 0; i--) {
        *p++ = 0;
    }

    p = (unsigned int *)fn_45ec10(g_00a83cf4, 0x12e00);
    g_00a844ec = p;
    for (i = 0x4b00; i != 0; i--) {
        *p++ = 0;
    }

    p = (unsigned int *)fn_45ec10(g_00a83cf4, 0x12e00);
    g_00a8416c = p;
    for (i = 0x4b00; i != 0; i--) {
        *p++ = 0;
    }

    p = (unsigned int *)fn_45ec10(g_00a83cf4, 0x12e00);
    g_00a8414c = p;
    for (i = 0x4b00; i != 0; i--) {
        *p++ = 0;
    }

    p = (unsigned int *)fn_45ec10(g_00a83cf4, 0x12e00);
    g_00a84490 = p;
    for (i = 0x4b00; i != 0; i--) {
        *p++ = 0;
    }

    p = (unsigned int *)fn_45ec10(g_00a83cf4, 0x12e00);
    g_00a84160 = p;
    for (i = 0x4b00; i != 0; i--) {
        *p++ = 0;
    }
}
