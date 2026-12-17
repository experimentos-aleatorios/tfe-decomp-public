/*
 * src/g83/t_4818b0.c -- Clean C reconstruction of 0x004818b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004818b0 (TU 83, GAME).
 * - Builds a 256KB lookup table (32x64x32 or 32x32x32 entries, 4 bytes each).
 * - Two paths based on g_00a86160->field_2c == 0x10.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <stdlib.h>

typedef struct G00a86160 {
    char pad[0x2c];
    int field_2c;
} G00a86160;

extern G00a86160 *g_00a86160;
extern void *__cdecl fn_49d140(unsigned int size);

unsigned int * __cdecl t_4818b0(void)
{
    unsigned int *base;
    unsigned int *p;
    int i;
    int j;
    int k;

    base = (unsigned int *)fn_49d140(0x40000);
    p = base;

    if (g_00a86160->field_2c == 0x10) {
        for (i = 0; i < 32; i++) {
            for (j = 0; j < 64; j++) {
                for (k = 0; k < 32; k++) {
                    unsigned int val;
                    val = (unsigned int)(((i - 16) < 0 ? 0 : i - 16) << 12);
                    val |= (unsigned int)(((j - 32) < 0 ? 0 : j - 32) << 6);
                    val |= (unsigned int)(((k - 16) < 0 ? 0 : k - 16) << 1);
                    *p++ = (val << 16) | val;
                }
            }
        }
    } else {
        for (i = 0; i < 32; i++) {
            for (j = 0; j < 32; j++) {
                for (k = 0; k < 32; k++) {
                    unsigned int val;
                    val = (unsigned int)(((i - 16) < 0 ? 0 : i - 16) << 11);
                    val |= (unsigned int)(((j - 16) < 0 ? 0 : j - 16) << 6);
                    val |= (unsigned int)(((k - 16) < 0 ? 0 : k - 16) << 1);
                    *p++ = (val << 16) | val;
                }
            }
        }
    }

    return base;
}
