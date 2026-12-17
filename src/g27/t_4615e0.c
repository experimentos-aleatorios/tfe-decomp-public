#include <stdio.h>
/*
 * probes/r_4615e0/cand.c -- Clean C reconstruction of 0x004615e0 (56 B + 8 B align = 64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004615e0..0x00461620 (TU 27).
 * - Semantics: Iterates 32 entries (stride 0x10054) in a global table at 0x005db3f0.
 *   For each entry whose dword at offset +4 is non-zero, calls fn_461540 and fn_4614c0
 *   with the entry index in ECX (__fastcall). Returns 1.
 * - Globals: g_005db3f0 is a pointer to an array of 0x10054-byte entries.
 * - Callees: fn_461540, fn_4614c0 (both __fastcall, take index in ECX).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Entry4615e0 {
    unsigned char pad0[4];
    int field4;
    unsigned char pad8[0x10054 - 8];
} Entry4615e0; /* sizeof == 0x10054 */

extern Entry4615e0 *g_005db3f0;
extern void __fastcall fn_461540(int idx);
extern void __fastcall fn_4614c0(int idx);

int __fastcall t_4615e0(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (g_005db3f0[i].field4 != 0) {
            fn_461540(i);
            fn_4614c0(i);
        }
    }
    return 1;
}
