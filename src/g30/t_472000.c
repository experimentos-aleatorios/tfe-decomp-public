/*
 * probes/r_472000/cand.c -- Clean C reconstruction of 0x00472000
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00472000..0x004720ba (186 B code / 192 B span)
 * - Semantics: Ensures a DirectDraw palette is created and set for the
 *   device object at this+0x578. If the palette slot is empty or
 *   fn_472af0 says no work needed, returns 1. Otherwise reads system
 *   palette entries, creates a DD palette via COM vtbl[5], and sets it
 *   via COM vtbl[31]. On failure logs an error and returns 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct IfaceVtbl {
    void *slots[5];
    int (__stdcall *CreatePalette)(void *self, unsigned int flags, void *entries, void **out, void *unused);
} IfaceVtbl;

typedef struct Iface {
    IfaceVtbl *vtbl;
} Iface;

typedef struct ObjB_vtbl {
    void *slots[31];
    int (__stdcall *SetPalette)(struct ObjB *self, void *palette);
} ObjB_vtbl;

typedef struct ObjB {
    ObjB_vtbl *vtbl; /* +0x00 */
} ObjB;

typedef struct ObjA {
    Iface *iface;       /* +0x00 */
    char pad4[4];       /* +0x04 */
    ObjB *pObjB;        /* +0x08 */
    char padC[4];       /* +0x0C */
    void *pPalette;     /* +0x10 */
} ObjA;

typedef struct This {
    char pad0[0x578];
    ObjA *pObjA; /* +0x578 */
} This;

extern int g_00a8612c;
extern unsigned int (__stdcall *g_004aa040)(int hdc, unsigned int start, unsigned int count, void *entries);
extern int __fastcall fn_472af0(ObjA *obj);
extern const char *__fastcall fn_471770(int hr);
extern void __cdecl fn_45b2b0(int level, const char *fmt, ...);

extern const char g_004b9974[];
extern const char g_004b9990[];

int __fastcall t_472000(This *self)
{
    unsigned char buf[0x400];
    ObjA *obj;

    obj = self->pObjA;
    if (obj->iface == 0) {
        return 1;
    }

    if (fn_472af0(obj) == 0) {
        return 1;
    }

    g_004aa040(g_00a8612c, 0, 256, buf);

    {
        Iface *iface = obj->iface;
        int hr;
        hr = iface->vtbl->CreatePalette(iface, 4, buf, &obj->pPalette, 0);
        if (hr != 0) {
            fn_45b2b0(7, g_004b9990, fn_471770(hr));
            return 0;
        }
    }

    {
        ObjB *pObjB = obj->pObjB;
        int hr;
        hr = pObjB->vtbl->SetPalette(pObjB, obj->pPalette);
        if (hr != 0) {
            fn_45b2b0(7, g_004b9974, fn_471770(hr));
            return 0;
        }
    }

    return 1;
}
