/*
 * probes/r_421860/READABLE.c -- Clean C reconstruction of 0x00421860 (43 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00421860 (TU 12, GAME). __fastcall.
 * - Semantics: Saves `this` (ecx) in esi, calls fn_4201e0(0xff, x) where x is the
 *   incoming edx (forwarded second argument), storing result r. Then reads byte at
 *   this+0x2f2, shifts left 4, indexes byte table g_00a362d9, and returns (r < table_byte)
 *   as 0/1.
 * - Inputs: this-pointer (ecx), forwarded int (edx).
 * - Globals: g_00a362d9 (byte table, indexed by (this->f_2f2 << 4)).
 * - Callees: fn_4201e0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 43/43 B code, 48 span, 0 differing bytes, lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct Obj {
    unsigned char pad[0x2f2];
    unsigned char f_2f2;
} Obj;

extern unsigned char g_00a362d9[];
extern int __fastcall fn_4201e0(int a, int b);

int __fastcall t_421860(Obj *self, int x)
{
    int r = fn_4201e0(0xff, x);
    unsigned char v = g_00a362d9[self->f_2f2 << 4];
    return r < v;
}
