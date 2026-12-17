/*
 * probes/r_47daa0/READABLE.c -- Clean C reconstruction of 0x0047daa0 (59 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047daa0..0x0047dae0 (TU 48).
 * - Semantics: Calls vtable slot 11 (offset 0x2c) on the object reached via
 *   g_00a7b3c8->obj, passing (self, ecx, edx, &g_007bcef4, &g_00a7b3d4,
 *   0, 0, 0). On failure, logs the "Lock rate" string through fn_45b2b0.
 *   Returns g_007bcef4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   PLANT OK.
 */

typedef struct Obj Obj;

typedef struct Vtbl {
    void *slots[11];
    int (__stdcall *slot11)(Obj *self, int ecx, int edx, int *a8, void *a7, int a4, int a5, int a6);
} Vtbl;

struct Obj {
    Vtbl *vtbl;
};

typedef struct GlobalA7B3C8 {
    char pad[0x3c];
    Obj *obj;
} GlobalA7B3C8;

extern GlobalA7B3C8 *g_00a7b3c8;
extern int g_00a7b3d4;
extern int g_007bcef4;
extern const char g_004c02d8[];
extern void __cdecl fn_45b2b0(int a2, const char *msg);

int __fastcall t_47daa0(int ecx, int edx)
{
    Obj *obj;
    int result;

    obj = g_00a7b3c8->obj;
    result = obj->vtbl->slot11(obj, ecx, edx, &g_007bcef4, &g_00a7b3d4, 0, 0, 0);
    if (result != 0) {
        fn_45b2b0(0, g_004c02d8);
    }
    return g_007bcef4;
}
