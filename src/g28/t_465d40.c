/*
 * probes/r_465d40/READABLE.c -- Clean C reconstruction of 0x00465d40 (411 B code / 416 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00465d40..0x00465edb (GAME, TU 28), 2 direct callers.
 * - Compiler: MSVC 5.0 SP3 CL.EXE 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Semantics: RenderDevice::CacheSurfaceHandle -- clones an existing DirectDraw surface
 *   identified by `handle` in the device's cached-surface list and adds the clone, with its
 *   freshly obtained GAPI handle, to the head of that list. Returns the new handle, or 0 on
 *   any failure (null args, handle not found, DDERR_DUPLICATE_OK / E_OUTOFMEMORY from
 *   DuplicateSurface).
 * - Flow: walk RenderDevice.head (+0x5f4) looking for node->handle (+0x10) == handle.
 *   Snapshot VRAM stats via IDirectDraw4::GetVidMem (vtbl +0x5c -> &caps,&total,&free1),
 *   clone the node's surface via DuplicateSurface (vtbl +0x1c), QueryInterface
 *   (IID g_004aa570) -> IDirectDrawSurface4, QueryInterface (IID g_004aa560) ->
 *   IDirectDrawSurface, GetHandle(vtbl +0x0c) with device desc (+0x5e8), re-snapshot VRAM
 *   into &free2, allocate a 0x18-byte node (fn_45ec00), fill it, link it at the head,
 *   bump the global live-object counter g_005f15fc, return the node handle.
 * - Error reporting: every failing HRESULT is formatted through fn_4794e0 (HRESULT ->
 *   string) and logged with fn_45b2b0(0, "<op> failed : %s", text); the two fatal HRESULTs
 *   short-circuit to `return 0` before any logging, matching the original CFG.
 * - Stack locals are declared in reverse address order so MSVC hands out slots at +0x00
 *   (var8), +0x08, +0x0c, +0x10, +0x1c, +0x20(hidden arg), +0x24, exactly as the target.
 * - The list scan must be `for (...; node != 0; node = node->next) { if (...) goto found; }`
 *   with the "not found" return emitted *after* the loop: a plain `while (node->handle != h)`
 *   makes MSVC rotate the loop and emit an extra 2 instructions of loop body.
 * - Globals: RenderDevice at ecx (+0x5e0 ddraw, +0x5e8 source desc, +0x5f4 list head);
 *   node layout {+0x00 flags, +0x04 surface, +0x08 other, +0x0c handleObj, +0x10 handle,
 *   +0x14 next}.
 * - Verification: screen.py RESULT: PASS (differing=0, relocs=17, issues=[]), lawcheck
 *   --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct IComObject IComObject;
typedef struct IComVtbl IComVtbl;
typedef struct SurfaceNode SurfaceNode;

/* Only the slots this function reaches are named; the rest are padding. */
struct IComVtbl {
    int (__stdcall *QueryInterface)(IComObject *self, const void *iid, void **out); /* 0x00 */
    void *unk1[2];
    int (__stdcall *GetHandle)(IComObject *self, const void *desc, int *handle);    /* 0x0c */
    void *unk4[3];
    int (__stdcall *DuplicateSurface)(IComObject *self, IComObject *src,
                                      IComObject **out);                            /* 0x1c */
    void *unk8[15];
    int (__stdcall *GetVidMem)(IComObject *self, int *caps, int *total,
                               int *freeMem);                                       /* 0x5c */
};

struct IComObject {
    IComVtbl *lpVtbl;
};

struct SurfaceNode {
    int flags;                 /* +0x00 */
    IComObject *surface;       /* +0x04 source surface this entry was cloned from */
    IComObject *other;         /* +0x08 IDirectDrawSurface4 of the clone */
    IComObject *handleObj;     /* +0x0c IDirectDrawSurface owning the GAPI handle */
    int handle;                /* +0x10 GAPI surface handle / list key */
    SurfaceNode *next;         /* +0x14 */
};

typedef struct RenderDevice {
    char pad0[0x5e0];
    IComObject *ddraw;         /* +0x5e0 primary DirectDraw object */
    int unk5e4;                /* +0x5e4 */
    const void *srcDesc;       /* +0x5e8 surface description used for handle queries */
    char pad5ec[8];
    SurfaceNode *head;         /* +0x5f4 cached-surface list */
} RenderDevice;

#define DDERR_DUPLICATE_OK 0x88760247
#define E_OUTOFMEMORY      0x8007000E

extern int g_005f15fc;                    /* live cached-surface counter */
extern const char g_004b7aa0[];           /* "GetHandle failed : %s" */
extern const char g_004b7ad4[];           /* "QueryInterface failed : %s" */
extern const char g_004b7b30[];           /* "DuplicateSurface failed : %s" */
extern const unsigned char g_004aa570[];  /* IID for the cloned surface */
extern const unsigned char g_004aa560[];  /* IID for the handle-owning surface */

extern int __cdecl fn_45b2b0(int a1, const char *msg, const char *text);
extern void *fn_45ec00(int size);
extern char *fn_4794e0(int hr);

int __fastcall t_465d40(RenderDevice *self, int handle)
{
    SurfaceNode *node;
    SurfaceNode *head;
    IComObject *handleObj;
    IComObject *surface;
    IComObject *other;
    int totalMem;
    int caps;
    int newHandle;
    int freeBefore;
    int freeAfter;
    int hr;

    if (self == 0 || handle == 0)
        return 0;

    for (node = self->head; node != 0; node = node->next) {
        if (node->handle == handle)
            goto found;
    }
    return 0;

found:
    self->ddraw->lpVtbl->GetVidMem(self->ddraw, &caps, &totalMem, &freeBefore);

    hr = self->ddraw->lpVtbl->DuplicateSurface(self->ddraw, node->surface, &surface);
    if (hr == DDERR_DUPLICATE_OK)
        return 0;
    if (hr == E_OUTOFMEMORY)
        return 0;
    if (hr != 0)
        fn_45b2b0(0, g_004b7b30, fn_4794e0(hr));

    hr = surface->lpVtbl->QueryInterface(surface, g_004aa570, (void **)&other);
    if (hr != 0)
        fn_45b2b0(0, g_004b7ad4, fn_4794e0(hr));

    hr = other->lpVtbl->QueryInterface(other, g_004aa560, (void **)&handleObj);
    if (hr != 0)
        fn_45b2b0(0, g_004b7ad4, fn_4794e0(hr));

    hr = handleObj->lpVtbl->GetHandle(handleObj, self->srcDesc, &newHandle);
    if (hr != 0)
        fn_45b2b0(0, g_004b7aa0, fn_4794e0(hr));

    head = self->head;
    self->ddraw->lpVtbl->GetVidMem(self->ddraw, &caps, &totalMem, &freeAfter);

    node = (SurfaceNode *)fn_45ec00(0x18);
    node->handleObj = handleObj;
    node->surface = surface;
    node->other = other;
    node->handle = newHandle;
    node->next = head;
    node->flags = 0;
    self->head = node;

    g_005f15fc++;
    return node->handle;
}
