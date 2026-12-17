/* 
 * probes/r_469640/cand.c -- Clean C reconstruction of 0x00469640
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469640..0x00469670 (TU 28, 46 B code / 48 B span).
 * - Packed span: contains t_469640 and t_469660 consecutively.
 * - EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 * - Semantics: t_469640 zeroes 32 entries of a 12-byte struct array at
 *   0x0079ac10 (three consecutive 32-bit fields per entry: a,b,c).
 *   t_469660 registers t_469670 as an atexit handler.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 under wibo 1.2.0.
 */

#include <stdlib.h>

typedef struct Entry12 {
    int a;
    int b;
    int c;
} Entry12; /* sizeof == 0x0c */

extern Entry12 g_0079ac10[32];

void __fastcall t_469670(void);

void __fastcall t_469640(void)
{
    int i;
    int *p;

    p = &g_0079ac10[0].c;
    for (i = 32; i != 0; i--) {
        p[-2] = 0;
        p[-1] = 0;
        p[0] = 0;
        p += 3;
    }
}

void __fastcall t_469660(void)
{
    atexit((void (__cdecl *)(void))t_469670);
}
