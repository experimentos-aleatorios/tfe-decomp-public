/*
 * probes/r_4695e0/READABLE.c -- Clean C reconstruction of 0x004695e0 (66 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004695e0 (TU 28).
 * - Semantics: Reads global object g_006aebe8 and issues two fastcall drawing
 *   calls, then returns 1.
 *   - fn_45e1f0(obj, obj, 0, 10, obj->w - 1, obj->h - 1, 0, 0, 0)
 *   - fn_45e470(obj, 0, obj->h - 10, obj->w, obj->h, 0)
 * - Globals: g_006aebe8 is a pointer to a small object with width at +4 and
 *   height at +8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj4695e0 {
    char pad0[4];
    int w; /* +4 */
    int h; /* +8 */
} Obj4695e0;

extern Obj4695e0 *g_006aebe8;
extern void __fastcall fn_45e1f0(void *a, void *b, int c, int d, int e, int f, int g, int h, int i);
extern void __fastcall fn_45e470(void *a, int b, int c, int d, int e, int f);

int __fastcall t_4695e0(void)
{
    Obj4695e0 *p = g_006aebe8;
    fn_45e1f0(p, p, 0, 10, p->w - 1, p->h - 1, 0, 0, 0);
    p = g_006aebe8;
    fn_45e470(p, 0, p->h - 10, p->w, p->h, 0);
    return 1;
}
