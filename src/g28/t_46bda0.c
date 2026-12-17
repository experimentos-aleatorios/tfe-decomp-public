/*
 * probes/r_46bda0/READABLE.c -- Clean C reconstruction of 0x0046bda0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046bda0..0x0046bde3 (67 B code, 80 B span incl. padding)
 * - Semantics: __fastcall method; if global g_0079eec0 is set and self->field_3c
 *   is non-null, calls vtable slot +0x48 on that object. On non-zero (error)
 *   result, formats "StopSound Error! (%X)" into a 256-byte stack buffer and
 *   passes it to fn_46b5a0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj46BDA0 {
    char pad[0x3C];
    void *field_3c;
} Obj46BDA0;

typedef struct Vtbl46BDA0 {
    char pad[0x48];
    int (__stdcall *slot48)(void *self);
} Vtbl46BDA0;

extern int g_0079eec0;
extern const char g_004b818c[];
extern void __cdecl fn_49c8f0(char *dst, const char *fmt, ...);
extern void __fastcall fn_46b5a0(char *buf);

void __fastcall t_46bda0(Obj46BDA0 *self)
{
    char buf[0x100];
    void *obj;
    int err;

    if (g_0079eec0 == 0)
        return;

    obj = self->field_3c;
    if (obj == 0)
        return;

    err = (*(Vtbl46BDA0 **)obj)->slot48(obj);
    if (err == 0)
        return;

    fn_49c8f0(buf, g_004b818c, err);
    fn_46b5a0(buf);
}
