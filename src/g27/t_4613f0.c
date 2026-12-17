/*
 * probes/r_4613f0/READABLE.c -- Clean C reconstruction of 0x004613f0 (53 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004613f0..0x00461430 (TU 27).
 * - Semantics: Registers an object in a slot table indexed by obj->field_08.
 *   Slot base is &g_005db420[idx * 7] (7 dwords = 28 bytes per slot).
 *   If slot[0] == 0, sets slot[0] = 1, appends obj to g_005d9428[g_005db3e8],
 *   and increments g_005db3e8.
 * - Globals: g_005db420 slot array, g_005db3e8 count, g_005d9428 object pointer array.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (64/64, differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj {
    unsigned char pad0[8];
    int field_08;
} Obj;

extern int g_005db420[];
extern int g_005db3e8;
extern Obj *g_005d9428[];

void __fastcall t_4613f0(Obj *obj)
{
    int idx = obj->field_08;
    int *slot = &g_005db420[idx * 7];

    if (slot[0] == 0) {
        slot[0] = 1;
        g_005d9428[g_005db3e8] = obj;
        g_005db3e8++;
    }
}
