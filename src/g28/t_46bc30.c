/*
 * probes/r_46bc30/READABLE.c -- Clean C reconstruction of 0x0046bc30 (98 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046bc30..0x0046bca0 (TU 28, GAME).
 * - Semantics: If global gate g_0079eec0 is set and this->obj at +0x3c exists,
 *   calls vtable slot +0x44 as __stdcall(obj, arg). On failure (nonzero HRESULT),
 *   formats "SetFreq Error! (%X)" into a 256-byte stack buffer via fn_49c8f0
 *   (sprintf-like), logs it via fn_46b5a0, and returns 0. On success returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

extern int g_0079eec0;
extern const char g_004b8138[];

extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);
extern void __fastcall fn_46b5a0(char *msg);

typedef struct Vtbl44 {
    void *pad[17];
    int (__stdcall *fn44)(void *self, int arg);
} Vtbl44;

typedef struct Obj3C {
    Vtbl44 *vtbl;
} Obj3C;

typedef struct This46bc30 {
    char pad[0x3c];
    Obj3C *obj;
} This46bc30;

int __fastcall t_46bc30(This46bc30 *self, int arg)
{
    char buf[256];
    Obj3C *obj;
    int hr;

    if (g_0079eec0 == 0)
        return 0;

    obj = self->obj;
    if (obj == 0)
        return 0;

    hr = obj->vtbl->fn44(obj, arg);
    if (hr != 0) {
        fn_49c8f0(buf, g_004b8138, hr);
        fn_46b5a0(buf);
        return 0;
    }

    return 1;
}
