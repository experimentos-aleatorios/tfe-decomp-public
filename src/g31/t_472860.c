/*
 * probes/r_472860/READABLE.c -- Clean C reconstruction of 0x00472860 (115 B, 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00472860 (TU 31, __fastcall, this in ECX).
 * - Semantics: Shuts down a DirectDraw/COM display object. If field_0 is NULL,
 *   returns 1. If field_14 is 0, calls RestoreDisplayMode (vtbl+0x4C) on field_4;
 *   on failure (hr != 0 and hr != DDERR_NOEXCLUSIVEMODE 0x887600e1), logs via
 *   fn_45b2b0(7, g_004bc588, fn_471770(hr)) and returns 0. Releases field_C,
 *   field_4, field_0 (vtbl+0x08, IUnknown::Release), nulls them, returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B span, 115 B code, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct DispObj {
    void *field_0;
    void *field_4;
    int field_8;
    void *field_C;
    int field_10;
    int field_14;
} DispObj;

extern const char * __fastcall fn_471770(int hr);
extern void __cdecl fn_45b2b0(int level, const char *fmt, const char *msg);
extern const char g_004bc588[];

int __fastcall t_472860(DispObj *self)
{
    void *obj;
    void **vtbl;
    long hr;

    if (self->field_0 == 0) {
        return 1;
    }

    if (self->field_14 == 0) {
        obj = self->field_4;
        vtbl = *(void ***)obj;
        hr = ((long (__stdcall *)(void *))vtbl[19])(obj);
        if (hr != 0 && hr != (long)0x887600e1) {
            fn_45b2b0(7, g_004bc588, fn_471770((int)hr));
            return 0;
        }
    }

    obj = self->field_C;
    vtbl = *(void ***)obj;
    ((unsigned long (__stdcall *)(void *))vtbl[2])(obj);

    obj = self->field_4;
    self->field_C = 0;
    vtbl = *(void ***)obj;
    ((unsigned long (__stdcall *)(void *))vtbl[2])(obj);

    obj = self->field_0;
    self->field_4 = 0;
    vtbl = *(void ***)obj;
    ((unsigned long (__stdcall *)(void *))vtbl[2])(obj);

    self->field_0 = 0;
    return 1;
}
