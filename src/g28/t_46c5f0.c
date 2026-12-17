/*
 * probes/r_46c5f0/READABLE.c -- Clean C reconstruction of 0x0046c5f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c5f0..0x0046c630 (59 B code / 64 B span, TU 28).
 * - Semantics: Shutdown/cleanup. Calls fn_4582d0(), then invokes two vtable
 *   methods on g_0079f00c (slots at +0x20 and +0x08), clears it, then invokes
 *   vtable slot +0x08 on g_0079f008 and clears it.
 * - Globals: g_0079f008, g_0079f00c (COM-like object pointers).
 * - Callees: fn_4582d0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (64 B, 0 differing), lawcheck --strict-code CLEAN,
 *   verify --plant OK.
 */

typedef struct Obj {
    void (__stdcall **vt)(struct Obj *);
} Obj;

extern void __fastcall fn_4582d0(void);
extern Obj *g_0079f008;
extern Obj *g_0079f00c;

void __fastcall t_46c5f0(void)
{
    Obj *obj;

    fn_4582d0();

    obj = g_0079f00c;
    (*obj->vt[8])(obj);
    obj = g_0079f00c;
    (*obj->vt[2])(obj);

    obj = g_0079f008;
    g_0079f00c = 0;
    (*obj->vt[2])(obj);
    g_0079f008 = 0;
}
