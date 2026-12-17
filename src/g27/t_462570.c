/*
 * probes/r_462570/READABLE.c -- PC.EXE 0x00462570
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00462570..0x00462590 (33 B code / 48 B span, TU 27).
 * - Semantics: checks global object g_00a866d8; if present, reads field +4.
 *   If field +4 is NULL and g_00a86168 != 1, loads vtable from that NULL
 *   object pointer and calls vtable slot 10 (offset 0x28) with argument 0.
 *   The NULL vtable deref is behavior-preserving with the original binary.
 * - Globals: g_00a866d8 (Obj*), g_00a86168 (int).
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj {
    void (__stdcall **vtable)(int);
    struct Obj *field4;
} Obj;

extern Obj *g_00a866d8;
extern int g_00a86168;

void __fastcall t_462570(void)
{
    Obj *p;
    Obj *q;
    void (__stdcall *fn)(int);

    p = g_00a866d8;
    if (p == 0) {
        return;
    }
    q = p->field4;
    if (q != 0) {
        return;
    }
    if (g_00a86168 == 1) {
        return;
    }
    fn = q->vtable[10];
    fn(0);
}
