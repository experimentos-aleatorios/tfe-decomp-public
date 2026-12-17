/*
 * probes/r_45b220/cand.c -- Clean C reconstruction of 0x0045b220 (81 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045b220..0x0045b271 (TU 26, GAME).
 * - Semantics: Loads data via fn_45b280/fn_45ec10, opens path with fn_45af50,
 *   writes via fn_45b140, closes with fn_45b0e0. Returns result or 0 on failure.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int __fastcall fn_45af50(char *path, unsigned int flags);
extern int __fastcall fn_45b0e0(void *p);
extern void __fastcall fn_45b140(void *a, void *b, unsigned int arg3);
extern int __fastcall fn_45b280(int a);
extern int __fastcall fn_45ec10(int a, int b);

int __fastcall t_45b220(char *path, int arg2)
{
    int v;
    int r;
    int h;

    v = fn_45b280((int)path);
    if (v == 0) {
        return 0;
    }

    r = fn_45ec10(arg2, v);
    h = fn_45af50(path, 0x8000);
    if (h == -1) {
        return 0;
    }

    fn_45b140((void *)h, (void *)r, (unsigned int)v);
    fn_45b0e0((void *)h);
    return r;
}
