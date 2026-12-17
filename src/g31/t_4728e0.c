/*
 * probes/r_4728e0/READABLE.c -- Clean C reconstruction of 0x004728e0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004728e0..0x00472926 (70 B code / 80 B span, TU 31).
 * - Semantics: Sets DirectDraw cooperative level on the object's DD interface
 *   (vtable+0x50, SetCooperativeLevel). Stores the flags argument to
 *   g_00a824c0 before the call. On failure, logs error via fn_45b2b0 with
 *   fn_471770 HRESULT-to-string, returns 0; on success returns 1.
 * - Inputs: ecx=this (object with DD interface at +4, hwnd at +28), edx=flags.
 * - Globals: g_00a824c0 (written).
 * - Callees: fn_471770 (HRESULT->string, __fastcall), fn_45b2b0 (log, cdecl).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (80/80 B, differing=0, lawcheck CLEAN),
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj4728e0 {
    char pad0[4];
    void *dd;           /* +0x04 */
    char pad8[0x20];    /* +0x08..+0x27 */
    int hwnd;           /* +0x28 */
} Obj4728e0;

extern int g_00a824c0;
extern const char * __fastcall fn_471770(int hr);
extern void fn_45b2b0(int level, const char *fmt, ...);
extern const char g_004bc5a8[];

int __fastcall t_4728e0(Obj4728e0 *self, int flags)
{
    void *dd;
    void **vt;
    int hr;

    dd = self->dd;
    if (dd == 0) {
        return 0;
    }

    g_00a824c0 = flags;
    dd = self->dd;
    vt = *(void ***)dd;
    hr = ((int (__stdcall *)(void *, int, int))vt[0x50 / 4])(dd, self->hwnd, flags);
    if (hr != 0) {
        fn_45b2b0(7, g_004bc5a8, fn_471770(hr));
        return 0;
    }

    return 1;
}
