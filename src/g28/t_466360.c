/*
 * probes/r_466360/READABLE.c -- Clean C reconstruction of 0x00466360
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00466360..0x00466410 (174 B code / 176 B span, TU 28/GAME)
 * - Semantics: Builds a {0,0,w,h} RECT from Obj466360::w/h (+0x5B4/+0x5B8).
 *   If g_005f15f8 == 0 or arg != 0, calls DDraw surface vtbl slot +0x30
 *   (Blt/color-fill style) with flags (1, rect, 1); on failure logs
 *   "Surface Clear Error :" via fn_464770(msg, hr) and returns 0.
 *   If Obj466360::field6e4 (+0x6E4) is set, performs a second vtbl+0x30 call
 *   with flags (1, rect, 2), same error handling. On success increments
 *   g_005f15f8 and returns 1.
 * - Globals: g_005f15f8 (int), g_004b7c80 ("Surface Clear Error :").
 * - Callee: fn_464770 (__fastcall, ecx=msg, edx=hr).
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Surface {
    struct SurfaceVtbl *vtbl;
} Surface;

typedef struct SurfaceVtbl {
    void *pad[12];
    long (__stdcall *fn30)(Surface *self, unsigned int flags, void *rect, unsigned int flags2);
} SurfaceVtbl;

typedef struct Obj466360 {
    char pad0[0x5b4];
    int w;            /* +0x5b4 */
    int h;            /* +0x5b8 */
    char pad5bc[0x5f0 - 0x5bc];
    Surface *surface; /* +0x5f0 */
    char pad5f4[0x6e4 - 0x5f4];
    int field6e4;     /* +0x6e4 */
} Obj466360;

extern int g_005f15f8;
extern const char g_004b7c80[];
extern void __fastcall fn_464770(const char *msg, long hr);

int __fastcall t_466360(Obj466360 *self, int arg)
{
    int rect[4];

    rect[0] = 0;
    rect[1] = 0;
    rect[2] = self->w;
    rect[3] = self->h;

    if (g_005f15f8 == 0 || arg != 0) {
        Surface *surf;
        long hr;

        surf = self->surface;
        hr = surf->vtbl->fn30(surf, 1, rect, 1);
        if (hr != 0) {
            fn_464770(g_004b7c80, hr);
            return 0;
        }
    }

    if (self->field6e4 != 0) {
        Surface *surf;
        long hr;

        surf = self->surface;
        hr = surf->vtbl->fn30(surf, 1, rect, 2);
        if (hr != 0) {
            fn_464770(g_004b7c80, hr);
            return 0;
        }
    }

    g_005f15f8++;
    return 1;
}
