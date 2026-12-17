/*
 * probes/r_46c720/READABLE.c -- Clean C reconstruction of 0x0046c720 (94 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c720..0x0046c780 (TU 28, 94 B code / 96 B span).
 * - Semantics: Iterates over g_0079f010[0..g_007a0150) object pointers;
 *   for each non-null object calls vtbl+0x20 (Shutdown) then vtbl+0x08
 *   (Release). Then destroys the single object at g_007a01e0 via vtbl+0x08
 *   (Release) and clears it. Resets g_007a0150 to 0 and returns 1.
 * - Globals: g_007a0150 (int count), g_007a01e0 (object ptr),
 *   g_0079f010 (object pointer array).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct IUnknownObj {
    struct IUnknownObjVtbl *vtbl;
} IUnknownObj;

typedef struct IUnknownObjVtbl {
    void (__stdcall *QueryInterface)(IUnknownObj *self); /* +0x00 */
    void (__stdcall *AddRef)(IUnknownObj *self);         /* +0x04 */
    void (__stdcall *Release)(IUnknownObj *self);        /* +0x08 */
    void (__stdcall *slot3)(IUnknownObj *self);          /* +0x0C */
    void (__stdcall *slot4)(IUnknownObj *self);          /* +0x10 */
    void (__stdcall *slot5)(IUnknownObj *self);          /* +0x14 */
    void (__stdcall *slot6)(IUnknownObj *self);          /* +0x18 */
    void (__stdcall *slot7)(IUnknownObj *self);          /* +0x1C */
    void (__stdcall *Shutdown)(IUnknownObj *self);       /* +0x20 */
} IUnknownObjVtbl;

extern int g_007a0150;
extern IUnknownObj *g_007a01e0;
extern IUnknownObj *g_0079f010[];

int __fastcall t_46c720(void)
{
    int i;
    IUnknownObj *obj;

    for (i = 0; i < g_007a0150; i++) {
        obj = g_0079f010[i];
        if (obj != 0) {
            obj->vtbl->Shutdown(obj);
            obj = g_0079f010[i];
            obj->vtbl->Release(obj);
        }
    }

    obj = g_007a01e0;
    if (obj != 0) {
        obj->vtbl->Release(obj);
        g_007a01e0 = 0;
    }

    g_007a0150 = 0;
    return 1;
}
