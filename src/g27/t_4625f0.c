/*
 * probes/r_4625f0/READABLE.c -- Clean C reconstruction of 0x004625f0 (289 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004625f0..0x00462711 (TU 27, GAME), 289 B code /
 *   304 B span (15 B of trailing 0x90 padding belongs to the next slot).
 * - Semantics: "restore all game surfaces" helper.  Given the gamesys object
 *   `obj`, it walks three surfaces:
 *     1. primary   -- obj->state->inner->surface   (state = obj[0x34], inner = state[0x578])
 *     2. back buf  -- obj->state->back->surface    (back  = state[0x04], skipped if NULL)
 *     3. screen    -- obj->surface                 (obj[0x14])
 *   For each it calls IsLost (surface vtable +0x60).  Only when the result is
 *   DDERR_SURFACELOST (0x887601C2) does it call Restore (vtable +0x6C) and:
 *     * DDERR_WRONGMODE (0x8876024B) -> re-bind via fn_4625a0(state, owner),
 *     * any other failure            -> fn_45b2b0(7, "<which> failed: %s",
 *                                       fn_471770(hr)) diagnostics,
 *   then fires the owner's optional restore callback at +0x24 (called with
 *   the vtable pointer for the primary case, with the object otherwise).
 * - Returns: always 1 (also 1 for a NULL `obj`).
 * - Note on control flow: the test order `hr == DDERR_WRONGMODE` / `hr != 0`
 *   is emitted by CL as "cmp wrongmode / jne" then "test hr,hr" -- i.e. the
 *   wrong-mode branch first -- which is why the error test is nested inside
 *   the non-wrongmode arm below.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 304/304 B built vs span, 0 differing bytes, lawcheck
 *   --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#define DDERR_SURFACELOST  ((long)0x887601C2)
#define DDERR_WRONGMODE    ((long)0x8876024B)

typedef long (__stdcall *IsLostFn)(void *self);
typedef long (__stdcall *RestoreFn)(void *self);

/* COM-style DirectDraw surface vtable (only the used slots are named). */
typedef struct SurfaceVtbl {
    void *slot[24];          /* 0x00 .. 0x5F */
    IsLostFn IsLost;         /* 0x60 */
    void *pad64[2];          /* 0x64 .. 0x6B */
    RestoreFn Restore;       /* 0x6C */
} SurfaceVtbl;

typedef struct Surface {
    SurfaceVtbl *vtbl;       /* 0x00 */
} Surface;

/* Any owner object holding a surface at +0x14 and a callback at +0x24. */
typedef struct SurfaceHolder {
    char pad00[0x14];        /* 0x00 .. 0x13 */
    Surface *surface;        /* 0x14 */
    char pad18[0x0C];        /* 0x18 .. 0x23 */
    void (__fastcall *onRestored)(struct SurfaceHolder *self); /* 0x24 */
} SurfaceHolder;

/* Inner table reached through ScreenState+0x578. */
typedef struct InnerTable {
    char pad00[0x08];        /* 0x00 .. 0x07 */
    Surface *surface;        /* 0x08 */
} InnerTable;

typedef struct StateVtbl {
    void *slot[9];           /* 0x00 .. 0x23 */
    void (__fastcall *onRestored)(void *self); /* 0x24 */
} StateVtbl;

/* Video/screen state: primary surface indirect, back buffer, callback vtable. */
typedef struct ScreenState {
    StateVtbl *vtbl;         /* 0x000 */
    SurfaceHolder *back;     /* 0x004 */
    char pad08[0x570];       /* 0x008 .. 0x577 */
    InnerTable *inner;       /* 0x578 */
} ScreenState;

/* Gamesys root object. */
typedef struct Gamesys {
    char pad00[0x14];        /* 0x00 .. 0x13 */
    Surface *surface;        /* 0x14 */
    char pad18[0x0C];        /* 0x18 .. 0x23 */
    void (__fastcall *onRestored)(struct Gamesys *self); /* 0x24 */
    char pad28[0x0C];        /* 0x28 .. 0x33 */
    ScreenState *state;      /* 0x34 */
} Gamesys;

extern int __fastcall fn_4625a0(ScreenState *state, void *target);
extern int __cdecl fn_45b2b0(int level, const char *fmt, const char *arg);
extern const char *__fastcall fn_471770(long hr);

extern const char g_004b6edc[];   /* ": Cannot restore surface (%s)" */
extern const char g_004b6efc[];   /* ": Cannot restore back surface (%s)" */
extern const char g_004b6f20[];   /* ": Cannot restore primary (%s)" */

int __fastcall t_4625f0(Gamesys *obj)
{
    ScreenState *state;
    InnerTable *inner;
    Surface *surf;
    long hr;

    if (obj == 0)
        return 1;

    state = obj->state;
    inner = state->inner;

    /* --- primary surface --- */
    surf = inner->surface;
    hr = surf->vtbl->IsLost(surf);
    if (hr == DDERR_SURFACELOST) {
        surf = inner->surface;
        hr = surf->vtbl->Restore(surf);
        if (hr != DDERR_WRONGMODE) {
            if (hr != 0)
                fn_45b2b0(7, g_004b6f20, fn_471770(hr));
        } else {
            fn_4625a0(state, state->vtbl);
        }
        if (state->vtbl->onRestored != 0)
            state->vtbl->onRestored(state->vtbl);
    }

    /* --- back buffer surface --- */
    if (state->back != 0) {
        surf = state->back->surface;
        hr = surf->vtbl->IsLost(surf);
        if (hr == DDERR_SURFACELOST) {
            surf = state->back->surface;
            hr = surf->vtbl->Restore(surf);
            if (hr != DDERR_WRONGMODE) {
                if (hr != 0)
                    fn_45b2b0(7, g_004b6efc, fn_471770(hr));
            } else {
                fn_4625a0(state, state->back);
            }
            if (state->back->onRestored != 0)
                state->back->onRestored(state->back);
        }
    }

    /* --- screen (front) surface --- */
    surf = obj->surface;
    hr = surf->vtbl->IsLost(surf);
    if (hr == DDERR_SURFACELOST) {
        surf = obj->surface;
        hr = surf->vtbl->Restore(surf);
        if (hr != DDERR_WRONGMODE) {
            if (hr != 0)
                fn_45b2b0(7, g_004b6edc, fn_471770(hr));
        } else {
            fn_4625a0(state, obj);
        }
        if (obj->onRestored != 0)
            obj->onRestored(obj);
    }

    return 1;
}
