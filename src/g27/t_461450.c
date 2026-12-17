/*
 * probes/r_461450/READABLE.c -- Clean C reconstruction of 0x00461450 (71 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00461450..0x004614a0 (TU 27).
 * - Semantics: Iterates the 2000-entry (0x1c-byte each) array at 0x005db410..0x005e8ed0.
 *   For each entry with field +0x0c == 0 and field +0x00 != 0, it subtracts
 *   field +0x18 from the global counter g_007a1884, calls fn_465fb0(g_005e96e8,
 *   entry->field0), and clears field +0x00. Always returns 1.
 * - The signed `jb` in the target comes from the MSVC pointer comparison lowered
 *   as a signed long compare; the (long) casts reproduce it exactly.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry {
    int field0;
    int field4;
    int field8;
    int fieldC;
    int field10;
    int field14;
    int field18;
} Entry; /* sizeof == 0x1c */

extern Entry g_005db410[2000];
extern int g_007a1884;
extern char g_005e96e8[];
extern void __fastcall fn_465fb0(void *ecx, int edx);

int __fastcall t_461450(void)
{
    Entry *p;
    for (p = g_005db410; (long)p < (long)&g_005db410[2000]; p++) {
        if (p->fieldC == 0 && p->field0 != 0) {
            g_007a1884 -= p->field18;
            fn_465fb0(g_005e96e8, p->field0);
            p->field0 = 0;
        }
    }
    return 1;
}
