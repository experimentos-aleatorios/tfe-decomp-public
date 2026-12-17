/*
 * probes/r_465ee0/READABLE.c -- Clean C reconstruction of 0x00465ee0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00465ee0..0x00465f49 (TU 28, GAME).
 * - Semantics: Find a surface node in owner->list whose key matches the
 *   requested key; call the surface's SetColorKey(DDCKEY_SRCBLT=8, &ck)
 *   with ck.low = ck.high = colorKey. On failure logs "Cannot set colorkey "
 *   via fn_45b2b0(0, msg). Returns 1 if node found (regardless of call
 *   result), 0 if invalid args or no matching node.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py RESULT: PASS (differing=0), lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct DDCOLORKEY {
    unsigned int dwColorSpaceLowValue;
    unsigned int dwColorSpaceHighValue;
} DDCOLORKEY;

typedef struct DDSurfaceVtbl {
    void *pad[0x1D]; /* 0x00..0x73 */
    long (__stdcall *SetColorKey)(void *self, unsigned int dwFlags, DDCOLORKEY *lpDDColorKey);
} DDSurfaceVtbl;

typedef struct DDSurface {
    DDSurfaceVtbl *lpVtbl;
} DDSurface;

typedef struct SurfaceNode {
    unsigned char pad0[0x8];
    DDSurface *surface;       /* +0x08 */
    unsigned char padC[0x4];
    void *key;                /* +0x10 */
    struct SurfaceNode *next; /* +0x14 */
} SurfaceNode;

typedef struct SurfaceOwner {
    unsigned char pad0[0x5F4];
    SurfaceNode *list;        /* +0x5F4 */
} SurfaceOwner;

extern void __cdecl fn_45b2b0(int code, const char *msg);
extern const char g_004b7b50[];

int __fastcall t_465ee0(SurfaceOwner *owner, void *key, unsigned int colorKey)
{
    SurfaceNode *node;
    DDCOLORKEY ck;

    if (owner == 0 || key == 0) return 0;

    for (node = owner->list; node != 0; node = node->next) {
        if (node->key == key) {
            ck.dwColorSpaceLowValue = colorKey;
            ck.dwColorSpaceHighValue = colorKey;
            if (node->surface->lpVtbl->SetColorKey(node->surface, 8, &ck) != 0) {
                fn_45b2b0(0, g_004b7b50);
            }
            return 1;
        }
    }
    return 0;
}
