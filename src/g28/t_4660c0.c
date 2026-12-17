/*
 * probes/r_4660c0/READABLE.c -- Clean C reconstruction of 0x004660c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004660c0..0x004661ab (235 B code / 240 B span), TU 28.
 * - Semantics: Ensures the renderer object has an active D3D surface. If no
 *   surface is set, it either uses sentinel g_00a86160 (no-create path) or
 *   initializes an embedded surface object at +0x04 via fn_45c8e0/fn_45c880
 *   and caches p578->field4 into +0x5e0. Then, for the sentinel path it
 *   configures via fn_45c950/fn_45d6d0 (flag 0x101 if g_00546ac8 else 1),
 *   reports "D3D RenderSurface failed" on null result; otherwise it configures
 *   with flag 2 and validates/checks backbuffer, reporting "D3D Double Buffer
 *   failed" if missing. Stores result handle at +0x5b0, dimensions at
 *   +0x5b4/+0x5b8, returns 1.
 * - Globals: g_00546ac8, sentinel g_00a86160, error strings g_004b7c48/64.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (240/235, differing=0, relocs=12), lawcheck CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct SurfObj {
    char pad0[4];
    void *backbuffer; /* +0x04 */
} SurfObj;

typedef struct Inner578 {
    char pad0[4];
    void *field4; /* +0x04 */
} Inner578;

typedef struct RenderObj {
    char pad0[0x578];
    Inner578 *p578; /* +0x578 */
} RenderObj;

typedef struct ThisObj {
    void *surface;       /* +0x000 */
    char embed4[0x5ac];  /* +0x004 .. +0x5af */
    void *result5b0;     /* +0x5b0 */
    int dimW;            /* +0x5b4 */
    int dimH;            /* +0x5b8 */
    char field5bc[0x10]; /* +0x5bc */
    int flag5cc;         /* +0x5cc */
    char pad5d0[0x10];   /* +0x5d0 */
    void *field5e0;      /* +0x5e0 */
} ThisObj;

extern int g_00546ac8;
extern char g_00a86160[];
extern const char g_004b7c48[]; /* "D3D Double Buffer failed" */
extern const char g_004b7c64[]; /* "D3D RenderSurface failed" */

extern void __fastcall fn_45c8e0(void);
extern void __fastcall fn_45c880(void *ecx, void *edx);
extern void __fastcall fn_45c950(void *ecx, void *edx, int a, int b, int c);
extern void *__fastcall fn_45d6d0(void *ecx, void *edx, int a, int b, int c);
extern void __cdecl fn_45b2b0(int code, const char *msg);

int __fastcall t_4660c0(ThisObj *self, int arg2, int arg3, int arg4)
{
    void *surf;

    surf = self->surface;
    if (surf == 0) {
        if (self->flag5cc == 0) {
            self->surface = g_00a86160;
        } else {
            fn_45c8e0();
            fn_45c880((void *)((char *)self + 4), (void *)((char *)self + 0x5bc));
            self->surface = (void *)((char *)self + 4);
        }
        surf = self->surface;
        self->field5e0 = ((RenderObj *)surf)->p578->field4;
    }

    if (surf == g_00a86160) {
        void *r;

        if (g_00546ac8 != 0) {
            fn_45c950(surf, (void *)arg2, arg3, arg4, 0x101);
        } else {
            fn_45c950(surf, (void *)arg2, arg3, arg4, 1);
        }
        r = fn_45d6d0(self->surface, (void *)arg2, arg3, arg4, 5);
        if (r == 0) {
            fn_45b2b0(0x15, g_004b7c64);
        }
        self->result5b0 = r;
    } else {
        fn_45c950(surf, (void *)arg2, arg3, arg4, 2);
        if (((SurfObj *)self->surface)->backbuffer == 0) {
            fn_45b2b0(0x15, g_004b7c48);
        }
        self->result5b0 = ((SurfObj *)self->surface)->backbuffer;
    }

    self->dimH = arg3;
    self->dimW = arg2;
    return 1;
}
