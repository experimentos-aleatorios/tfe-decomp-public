/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b900..0x0046b925 (37 B code / 48 B span, TU 28).
 * - Semantics: if global COM interface pointer at 0x79eec0 is non-null, call its
 *   vtable slot at +8 (IUnknown::Release, stdcall), clear the global to NULL,
 *   load g_00a864a8 into ECX, and tail-call fn_45ee00; otherwise return.
 * - Globals: g_0079eec0 (IUnknown*), g_00a864a8 (passed in ECX).
 * - Callee: fn_45ee00 (tail-called with ECX = g_00a864a8).
 */
typedef struct IUnknownLike {
    void (__stdcall **vtable)(struct IUnknownLike *self);
} IUnknownLike;

extern IUnknownLike *g_0079eec0;
extern void *g_00a864a8;
extern void __fastcall fn_45ee00(void *ecx);

void __fastcall t_46b900(void)
{
    IUnknownLike *p = g_0079eec0;
    if (p) {
        p->vtable[2](p);
        g_0079eec0 = 0;
        fn_45ee00(g_00a864a8);
    }
}
