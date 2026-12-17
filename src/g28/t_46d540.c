#include <string.h>

/*
 * probes/r_46d540/READABLE.c -- Clean C reconstruction of 0x0046d540
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046d540..0x0046d5a6 (TU 28, GAME), 102 B code / 112 B span.
 * - Semantics: Allocates size+offset via fn_45ec00, where offset is 0x10000
 *   when flag!=0 else 0. Computes fill pointer as (result & mask) + offset
 *   with mask 0xFFFF0000 when flag!=0 else 0xFFFFFFFF. Zeroes `size` bytes
 *   at fill pointer, records allocation in g_00a842e0[g_00a842b8++],
 *   adds size+offset to g_00a83cf8, returns fill pointer.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

extern unsigned char *__fastcall fn_45ec00(unsigned int size);
extern void *__cdecl memset(void *dst, int val, unsigned int len);
extern int g_00a83cf8;
extern int g_00a842b8;
extern unsigned char *g_00a842e0[];

unsigned char *__fastcall t_46d540(unsigned int size, int flag)
{
    unsigned int offset;
    unsigned int mask;
    unsigned char *result;
    unsigned char *fill;

    offset = flag ? 0x10000u : 0;
    result = fn_45ec00(size + offset);
    mask = flag ? 0xFFFF0000u : 0xFFFFFFFFu;
    fill = (unsigned char *)(((unsigned int)result & mask) + offset);
    memset(fill, 0, size);

    g_00a842e0[g_00a842b8] = result;
    g_00a842b8++;
    g_00a83cf8 += (int)(size + offset);
    return fill;
}
