/*
 * probes/r_472d00/cand.c -- Clean C reconstruction of 0x00472d00
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00472d00 (TU 31, 74 B code / 80 B span).
 * - Semantics: Stores context globals, calls EnumDisplayModes-like vtable method
 *   at offset 0x20 on a D3D object obtained via ctx->field578->field4; on failure
 *   logs error via fn_45b2b0 and returns 0, on success returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct D3DObj {
    void **vtable;
} D3DObj;

typedef struct D3DWrapper {
    char pad[4];
    D3DObj *obj;
} D3DWrapper;

typedef struct Ctx {
    char pad[0x578];
    D3DWrapper *d3d;
} Ctx;

extern Ctx *g_007a0c08;
extern int g_007a0c0c;
extern const char g_004bc654[];

extern char *__fastcall fn_471770(int hr);
extern void __cdecl fn_45b2b0(int level, const char *fmt, ...);
extern void __stdcall fn_472c80(void);

int __fastcall t_472d00(Ctx *ctx, int param)
{
    D3DWrapper *d3d;
    D3DObj *obj;
    int hr;

    d3d = ctx->d3d;
    g_007a0c0c = param;
    g_007a0c08 = ctx;
    obj = d3d->obj;
    hr = ((int (__stdcall *)(D3DObj *, int, int, int, void (__stdcall *)(void)))obj->vtable[8])(
        obj, 0, 0, 0, fn_472c80);
    if (hr != 0) {
        fn_45b2b0(7, g_004bc654, fn_471770(hr));
        return 0;
    }
    return 1;
}
