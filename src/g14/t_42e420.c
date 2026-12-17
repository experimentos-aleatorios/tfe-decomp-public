/*
 * src/g14/t_42e420.c -- Clean C reconstruction of 0x0042e420 (61 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e420..0x0042e460 (TU 14, GAME).
 * - Semantics: zeroes 0x124 bytes at g_00a37c40 via intrinsic memset, clears the
 *   leading short flag of all 24 entries in g_00a3726c[24] (stride 0x14), and
 *   clears fields a/b/c of all 100 entries in g_00a37780[100] (stride 0x0c).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>
#pragma intrinsic(memset)

typedef struct Slot20 {
    short flag;
    unsigned char pad[0x12];
} Slot20;

typedef struct Slot12 {
    int a;
    int b;
    short c;
    short pad;
} Slot12;

extern Slot20 g_00a3726c[24];
extern Slot12 g_00a37780[100];
extern unsigned char g_00a37c40[0x124];

void __fastcall t_42e420(void)
{
    int i;

    memset(g_00a37c40, 0, sizeof(g_00a37c40));

    for (i = 0; i < 24; i++) {
        g_00a3726c[i].flag = 0;
    }

    for (i = 0; i < 100; i++) {
        g_00a37780[i].a = 0;
        g_00a37780[i].b = 0;
        g_00a37780[i].c = 0;
    }
}
