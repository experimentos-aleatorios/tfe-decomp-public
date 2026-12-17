/*
 * probes/r_462e10/READABLE.c -- Clean C reconstruction of 0x00462e10 (240 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00462e10..0x00462f00 (TU 28, GAME).
 * - Semantics: Releases/unlocks texture/surface resources on a SurfaceObj.
 *   type==6: if field_30 is NULL, logs "Not a texture !" (level 0x15) and
 *     returns; else COM Release field_30 (vtbl+8) and clear it.
 *   type==8: zero 0x6C-byte DDSURFACEDESC, set dwSize=0x6C, dwFlags=0xFF9EE,
 *     GetSurfaceDesc (vtbl+0x58); on failure log " : GetSurfaceDesc Failed".
 *     Subtract field_08*lPitch from g_00546b50; Unlock (vtbl+0x98, NULL);
 *     on unexpected HRESULT (not S_OK, not DDERR_NOTLOCKED 0x887602A8) log
 *     " : PageUnlock (%s)" with fn_471770(hr).
 *   Always: Release surface (+0x14, vtbl+8), Release field_28 (+0x28, vtbl+8),
 *     clear both pointers.
 * - Globals: g_00546b50 (DWORD).
 * - Callees: fn_45b2b0 (cdecl variadic log), fn_471770 (__fastcall HRESULT->str).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (240/240, differing=0), lawcheck --strict-code CLEAN.
 */

typedef unsigned int DWORD;
typedef unsigned char BYTE;

typedef struct SurfaceObj {
    BYTE pad0[0x08];
    int field_08;           /* +0x08 */
    BYTE pad0C[0x04];
    int type;               /* +0x10 */
    void *surface;          /* +0x14 */
    BYTE pad18[0x10];
    void *field_28;         /* +0x28 */
    BYTE pad2C[0x04];
    void *field_30;         /* +0x30 */
} SurfaceObj;

typedef struct DDSurfDesc {
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwHeight;
    DWORD dwWidth;
    DWORD lPitch;
    BYTE pad14[0x58];
} DDSurfDesc; /* 0x6C */

typedef int (__stdcall *PfnVtbl1)(void *);
typedef int (__stdcall *PfnVtbl2)(void *, void *);

extern DWORD g_00546b50;

extern void __cdecl fn_45b2b0(int level, const char *fmt, ...);
extern const char *__fastcall fn_471770(DWORD hr);

extern const char g_004b708c[]; /* " : GetSurfaceDesc Failed" */
extern const char g_004b7148[]; /* " : PageUnlock (%s)" */
extern const char g_004b715c[]; /* "Not a texture !" */

void __fastcall t_462e10(SurfaceObj *self)
{
    void *surface;
    DDSurfDesc desc;
    DWORD *p;
    int i;

    surface = self->surface;

    if (self->type == 6) {
        void *obj = self->field_30;
        if (obj == 0) {
            fn_45b2b0(0x15, g_004b715c);
            return;
        }
        {
            void **vtbl = *(void ***)obj;
            ((PfnVtbl1)vtbl[2])(obj);
        }
        self->field_30 = 0;
    }

    if (self->type == 8) {
        p = (DWORD *)&desc;
        for (i = 0x1B; i != 0; i--) {
            *p++ = 0;
        }
        desc.dwSize = 0x6C;
        desc.dwFlags = 0xFF9EE;

        {
            void **vtbl = *(void ***)surface;
            if (((PfnVtbl2)vtbl[22])(surface, &desc) != 0) {
                fn_45b2b0(8, g_004b708c);
                return;
            }
        }

        g_00546b50 -= self->field_08 * (int)desc.lPitch;

        {
            void **vtbl = *(void ***)surface;
            int hr = ((PfnVtbl2)vtbl[38])(surface, 0);
            if (hr != 0 && hr != (int)0x887602A8) {
                fn_45b2b0(8, g_004b7148, fn_471770((DWORD)hr));
            }
        }
    }

    {
        void **vtbl = *(void ***)surface;
        ((PfnVtbl1)vtbl[2])(surface);
    }
    {
        void *obj = self->field_28;
        void **vtbl = *(void ***)obj;
        ((PfnVtbl1)vtbl[2])(obj);
    }
    self->surface = 0;
    self->field_28 = 0;
}
