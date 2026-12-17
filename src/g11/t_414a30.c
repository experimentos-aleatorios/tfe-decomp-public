/*
 * src/g00/t_414a30.c -- Clean C reconstruction of 0x00414a30 (64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00414a30..0x00414a6f (TU 11).
 * - Semantics: For each of `o->count` (unsigned char) entries in `o->arr`
 *   (unsigned short, starting at offset 0x32), if the entry value is less
 *   than global `g_00a36632`, OR 0x00000c00 into `g_00a2fa00[entry * 9]`.
 * - Inputs: __fastcall ecx = Obj *o.
 * - Globals: g_00a36632 (short threshold), g_00a2fa00 (int * array, stride 9 ints).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, plant OK.
 */

extern short g_00a36632;
extern int *g_00a2fa00;

typedef struct Obj {
    unsigned char pad[0x2d];
    unsigned char count;
    unsigned char pad2[4];
    unsigned short arr[1];
} Obj;

void __fastcall t_414a30(Obj *o)
{
    int i = 0;
    if (o->count <= 0)
        return;
    {
        unsigned short *p = &o->arr[0];
        do {
            int v = *p;
            if (v < g_00a36632) {
                g_00a2fa00[v * 9] |= 0x00000c00;
            }
            i++;
            p++;
        } while (i < o->count);
    }
}
