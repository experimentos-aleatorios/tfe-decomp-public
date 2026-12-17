/*
 * probes/r_47dae0/READABLE.c -- Clean C reconstruction of 0x0047dae0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047dae0..0x0047db14 (52 B code, 64 B span with
 *   trailing alignment nops).
 * - Semantics: Reads a global object pointer from g_00a7b3c8 (+0x3c), then
 *   calls its vtable method at slot 0x4c as stdcall(obj, g_007bcef4,
 *   g_00a7b3d4, 0, 0). If the call returns non-zero, reports "UnLock rate"
 *   via fn_45b2b0(0, g_004c02e4).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (64/52/64, differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Obj {
    void *vtable;
} Obj;

typedef struct VTable {
    void *slots[19]; /* up to 0x4c / 4 */
    int (__stdcall *fn4c)(Obj *self, int a1, int a2, int a3, int a4);
} VTable;

typedef struct GlobalA {
    unsigned char pad0[0x3c];
    Obj *obj;
} GlobalA;

extern GlobalA *g_00a7b3c8;
extern int g_00a7b3d4;
extern int g_007bcef4;
extern void __cdecl fn_45b2b0(int a, const char *msg);
extern const char g_004c02e4[];

void __fastcall t_47dae0(void)
{
    GlobalA *ga;
    Obj *obj;
    int result;

    ga = g_00a7b3c8;
    obj = ga->obj;
    result = ((VTable *)obj->vtable)->fn4c(obj, g_007bcef4, g_00a7b3d4, 0, 0);
    if (result != 0) {
        fn_45b2b0(0, g_004c02e4);
    }
}
