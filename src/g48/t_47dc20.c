/*
 * probes/r_47dc20/READABLE.c -- Clean C reconstruction of 0x0047dc20 (41 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047dc20..0x0047dc50 (TU 48, GAME).
 * - Semantics: Reads global g_00a7b3c8, takes its object pointer at +0x3C,
 *   and invokes vtable slot 12 (+0x30) as stdcall(obj, 0, 0, 1). Then sets
 *   g_007bcef0 = 1 and g_00a7b3cc = 0.
 * - Globals: g_00a7b3c8 (struct with field3C at +0x3C), g_007bcef0, g_00a7b3cc.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (48/48 B, differing=0), lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj3C {
    void (__stdcall **vtable)(void);
} Obj3C;

typedef struct GlobalB3C8 {
    char pad0[0x3C];
    Obj3C *field3C;
} GlobalB3C8;

extern GlobalB3C8 *g_00a7b3c8;
extern int g_007bcef0;
extern int g_00a7b3cc;

void __fastcall t_47dc20(void)
{
    Obj3C *obj;

    obj = g_00a7b3c8->field3C;
    ((void (__stdcall *)(Obj3C *, int, int, int))obj->vtable[12])(obj, 0, 0, 1);
    g_007bcef0 = 1;
    g_00a7b3cc = 0;
}
