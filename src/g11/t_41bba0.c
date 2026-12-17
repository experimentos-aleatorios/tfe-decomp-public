#include <windows.h>
/*
 * probes/r_41bba0/cand.c
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041bba0..0x0041c05 (TU 11, GAME).
 * - __fastcall: ecx=S0*, edx=S2*, stack args: S1* c, int d, int e (ret 0xc).
 * - Uses abs() intrinsic for c->f_64 magnitude (cdq/xor/sub pattern).
 * - Leaf, 6 blocks, 1 loop back-edge.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

#include <stdlib.h>

typedef struct S0 {
    unsigned char pad[0x2b8];
    short f_2b8;
} S0;

typedef struct S1 {
    unsigned char pad[0x64];
    short f_64;
} S1;

typedef struct S2 {
    int pad0;
    int a[3];
    int b[3];
} S2;

int __fastcall t_41bba0(S0 *a, S2 *b, S1 *c, int d, int e)
{
    int esi;
    int i;

    if (a->f_2b8 != 0) {
        esi = abs((int)c->f_64) * 2 + 1;
    } else {
        esi = 0;
    }

    for (i = 0; i < 3; i++) {
        int val1;
        int val2;
        int ebp;
        int eax;

        val1 = b->a[i];
        val2 = b->b[i];
        ebp = esi + val2;
        eax = val1 - esi;

        if (d < ebp) {
            if (d >= eax || e >= eax) {
                return 1;
            }
        }
    }

    return 0;
}