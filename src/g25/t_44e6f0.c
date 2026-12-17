/*
 * probes/r_44e6f0/READABLE.c -- Clean C reconstruction of 0x0044e6f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044e6f0..0x0044e707 (23 B code, 32 B span).
 * - Semantics: Unpacks three signed 16-bit values from a struct at ECX
 *   (offsets 0,2,4), pushes them as ints in reverse order (z,y,x), sets ECX
 *   to the second argument, and calls fn_44e580(ctx, x, y, z).
 * - Calling convention: __fastcall (ECX=v, EDX=ctx).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant OK.
 */

typedef struct Vec3S16 {
    short x;
    short y;
    short z;
} Vec3S16;

extern void __fastcall fn_44e580(void *ctx, int x, int y, int z);

void __fastcall t_44e6f0(Vec3S16 *v, void *ctx)
{
    fn_44e580(ctx, (int)v->x, (int)v->y, (int)v->z);
}
