/*
 * src/g31/t_472930.c -- Clean C reconstruction of 0x00472930 (96 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00472930..0x00472990 (TU 31, GAME), __fastcall(self, param2, param3).
 * - Semantics: Dispatches DirectDraw cooperative-level flags via fn_4728e0 on
 *   self->field_578 based on state flags (+0x568, +0x57c), message code 0x100,
 *   and whether param3 differs from g_00a8613c (flag 0x11 vs 0x08).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj4728e0 {
    char pad0[4];
    void *dd;
    char pad8[0x20];
    int hwnd;
} Obj4728e0;

typedef struct Obj472930 {
    char pad0[0x568];
    int field_568;
    char pad56c[0x0c];
    Obj4728e0 *field_578;
    int field_57c;
} Obj472930;

extern int g_00a8613c;
extern int __fastcall fn_4728e0(Obj4728e0 *self, int flags);

void __fastcall t_472930(Obj472930 *self, int param2, int param3)
{
    Obj4728e0 *ctx = self->field_578;
    int v = self->field_57c;
    if (v != 0) goto compute;
    v = self->field_568;
    if (v != 0) {
        fn_4728e0(ctx, 8);
        return;
    }
    if (param2 == 0x100) goto compute;
    fn_4728e0(ctx, 0x11);
    return;
compute:
    {
        int t = param3 - g_00a8613c;
        t = (t != 0) ? -1 : 0;
        t = (t & 9) + 8;
        fn_4728e0(ctx, t);
    }
}
