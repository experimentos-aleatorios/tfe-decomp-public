/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469590..0x004695e0 (80 B span, 79 B code + 1 B nop)
 * - Semantics: Scales a 4-int rect from src into dst using global X/Y factors
 *   (g_004b5c68, g_004b5c6c), then calls fn_46b070(g_006aebe8, src, dst, 0).
 *   Returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct ScaledRect {
    int x0;
    int y0;
    int x1;
    int y1;
} ScaledRect;

extern int g_004b5c68;
extern int g_004b5c6c;
extern int g_006aebe8;

extern void __fastcall fn_46b070(void *unused, int arg, ScaledRect *src, ScaledRect *dst, int flag);

int __fastcall t_469590(void *unused, ScaledRect *src, ScaledRect *dst)
{
    dst->x0 = src->x0 * g_004b5c68;
    dst->y0 = src->y0 * g_004b5c6c;
    dst->x1 = src->x1 * g_004b5c68;
    dst->y1 = src->y1 * g_004b5c6c;
    fn_46b070(unused, g_006aebe8, src, dst, 0);
    return 1;
}
