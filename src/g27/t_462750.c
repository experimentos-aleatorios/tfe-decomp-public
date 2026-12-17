/*
 * probes/r_462750/READABLE.c -- Clean C reconstruction of 0x00462750 (98 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00462750..0x004627BF (TU 27). 98 bytes of code plus 14 alignment NOPs.
 * - Semantics: Repeatedly asks the held surface for its flip status through vtable slot 11
 *   (offset 0x2C). Status 0x887601AE triggers fn_46c6b0(), 0x887601C2 calls
 *   fn_462720(self->field_0, 0) and retries only on nonzero success, 0x8876021C retries,
 *   and 0 ends the loop. Any other status is reported via fn_45b2b0(8,
 *   " : FlipBmap Failed  (%s)", fn_471770(status)) before returning.
 * - Types: FlipObj embeds the holder pointer at offset 0x578; SurfaceHolder embeds the
 *   surface pointer at offset 0x8. The status result is signed, so the original comparison
 *   order is preserved by a switch over the negative HRESULT-like constants.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct SurfaceHolder {
    char pad0[8];
    void *surface;
} SurfaceHolder;

typedef struct FlipObj {
    void *field_0;
    char pad4[0x574];
    SurfaceHolder *holder;
} FlipObj;

typedef int (__stdcall *FlipFn)(void *, int, int);

extern int __fastcall fn_462720(void *obj, int arg);
extern void __fastcall fn_46c6b0(void);
extern const char * __fastcall fn_471770(int hr);
extern void __cdecl fn_45b2b0(int level, const char *fmt, ...);
extern const char g_004b6f40[];

void __fastcall t_462750(FlipObj *self)
{
    SurfaceHolder *holder;
    void *surface;
    int hr;

    holder = self->holder;
    for (;;) {
        surface = holder->surface;
        hr = (*(FlipFn **)surface)[11](surface, 0, 0);
        switch (hr) {
        case 0x887601AE:
            fn_46c6b0();
            break;
        case 0x887601C2:
            if (fn_462720(self->field_0, 0) == 0)
                return;
            break;
        case 0x8876021C:
            break;
        case 0:
            return;
        default:
            fn_45b2b0(8, g_004b6f40, fn_471770(hr));
            return;
        }
    }
}
