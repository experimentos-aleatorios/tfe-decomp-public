/*
 * probes/r_44dda0/READABLE.c -- Clean C reconstruction of 0x0044dda0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044dda0..0x0044de7c (219 B code / 224 B span, TU 25/GAME)
 * - Semantics: Calls fn_458780 to transform/setup a point, adds source-object
 *   offsets (ox/oy/oz at +0x14/+0x18/+0x1c) to the point, then appends the
 *   point and metadata into parallel global arrays when g_00a2d810 < g_00a36694.
 * - Signature: void __fastcall t_44dda0(int arg1, SrcObj *src, void *sarg0, Vec3 *pt, short w)
 *   ret 0xC; ecx=arg1, edx=src, stack args: sarg0, pt, w.
 * - Globals: g_00a2d810 count/index, g_00a36694 capacity, g_00a36698 point array
 *   (stride 0x10), g_00a3669c/a0/a4 parallel metadata arrays.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify PLANT OK.
 */

typedef struct Vec3 {
    int x;
    int y;
    int z;
} Vec3;

typedef struct Entry16 {
    int x;
    int y;
    int z;
    short w;
    short pad;
} Entry16;

typedef struct SrcObj {
    char pad0[0x14];
    int ox;
    int oy;
    int oz;
} SrcObj;

extern void __fastcall fn_458780(SrcObj *src, void *sarg0, Vec3 *pt);

extern unsigned int g_00a2d810;
extern unsigned int g_00a36694;
extern Entry16 *g_00a36698;
extern int *g_00a3669c;
extern int *g_00a366a0;
extern int *g_00a366a4;

void __fastcall t_44dda0(int arg1, SrcObj *src, void *sarg0, Vec3 *pt, short w)
{
    fn_458780(src, sarg0, pt);

    pt->x += src->ox;
    pt->y += src->oy;
    pt->z += src->oz;

    if (g_00a2d810 < g_00a36694) {
        g_00a36698[g_00a2d810].x = pt->x;
        g_00a36698[g_00a2d810].y = pt->y;
        g_00a36698[g_00a2d810].z = pt->z;
        g_00a36698[g_00a2d810].w = w;
        g_00a366a0[g_00a2d810] = 0;
        g_00a3669c[g_00a2d810] = arg1;
        g_00a366a4[g_00a2d810] = 0;
        g_00a2d810++;
    }
}
