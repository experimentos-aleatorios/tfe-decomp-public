/*
 * probes/r_42e5c0/READABLE.c -- Clean C reconstruction of PC.EXE 0x0042e5c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e5c0..0x0042e5e4 (TU 14).
 * - Semantics: fastcall(a in ecx, b in dx). Computes mask = 1 << (int)b, calls
 *   fn_458150(a, mask), then stores (short)a into g_00a3726c[(int)b] (stride 0x14).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 37/37 B code, 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Slot20 {
    short value;
    unsigned char pad[18];
} Slot20; /* sizeof == 0x14 */

extern Slot20 g_00a3726c[];
extern void __fastcall fn_458150(int a, int mask);

void __fastcall t_42e5c0(int a, short index)
{
    int i = (int)index;
    fn_458150(a, 1 << i);
    g_00a3726c[i].value = (short)a;
}
