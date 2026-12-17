/*
 * probes/r_418b20/READABLE.c -- Clean C reconstruction of 0x00418b20 (92 B + 4 B align = 96 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00418b20..0x00418b80 (TU 11, GAME). Leaf function.
 * - Semantics: Searches a 24-entry table at 0x00a366dc (each entry 3 ints: key0,key1,key2)
 *   for an entry whose three fields equal (ecx, edx, stack arg). If found, returns.
 *   Otherwise scans for the first entry whose second field has bit 0x40 clear, stores
 *   (ecx, edx, stack arg) there, and returns. If none free, returns without writing.
 * - __fastcall: ecx = a, edx = b, stack = c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct {
    int f0;
    int f1;
    int f2;
} S_418b20;

extern S_418b20 g_00a366dc[24];

void __fastcall t_418b20(int a, int b, int c)
{
    int i;
    for (i = 0; i < 24; i++) {
        if (a == g_00a366dc[i].f0 &&
            b == g_00a366dc[i].f1 &&
            c == g_00a366dc[i].f2) {
            return;
        }
    }
    for (i = 0; i < 24; i++) {
        if (!(g_00a366dc[i].f1 & 0x40)) {
            g_00a366dc[i].f0 = a;
            g_00a366dc[i].f1 = b;
            g_00a366dc[i].f2 = c;
            return;
        }
    }
}
