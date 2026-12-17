/*
 * probes/r_465a60/READABLE.c -- Clean C reconstruction of 0x00465a60 (66 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00465a60 (TU 28, GAME).
 * - Semantics: Sets a DirectDraw palette on a COM-like surface object.
 *   __fastcall args: (a=ecx, b=edx, c=stack). Returns 1 if args are valid and
 *   the SetPalette call path was taken, 0 if any argument is NULL.
 *   Loads surface object from b+0x14, calls vtbl[31] (offset 0x7c, SetPalette)
 *   as stdcall(obj, c). On failure, formats/logs "SetPalette failed : %s"
 *   using fn_4794e0(hr) and fn_45b2b0(0, fmt, ...).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern const char g_004b7a88[];
extern void __cdecl fn_45b2b0(int a, const char *fmt, ...);
extern const char *__fastcall fn_4794e0(int hr);

int __fastcall t_465a60(void *a, void *b, void *c)
{
    void *obj;
    int hr;
    void **vtbl;

    if (a == 0 || b == 0)
        return 0;
    if (c == 0)
        return 0;

    obj = *(void **)((char *)b + 0x14);
    vtbl = *(void ***)obj;
    hr = ((int (__stdcall *)(void *, void *))vtbl[31])(obj, c);
    if (hr != 0) {
        fn_45b2b0(0, g_004b7a88, fn_4794e0(hr));
    }
    return 1;
}
