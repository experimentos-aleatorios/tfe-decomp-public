/*
 * probes/r_465f50/READABLE.c -- Clean C reconstruction of 0x00465f50
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00465f50..0x00465faf (95 B code / 96 B span, TU 28).
 * - Semantics: finds a palette entry in the linked list at obj+0x5F4 whose
 *   key matches the second argument; calls the COM SetPalette vmethod
 *   (vtable slot 0x7C) with the third argument as the palette. On failure
 *   logs "SetPalette failed : %s" via fn_45b2b0. Returns 1 when an entry
 *   was found (regardless of the COM call result), 0 otherwise. A NULL
 *   next pointer makes the scan fall through to the shared return-0 path.
 * - Inputs: __fastcall(obj in ECX, key in EDX, pal on stack).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct PaletteEntry {
    char pad0[8];
    void *palette;             /* +0x08 */
    char padC[4];
    int key;                   /* +0x10 */
    struct PaletteEntry *next; /* +0x14 */
} PaletteEntry;

typedef struct PaletteObj {
    char pad0[0x5F4];
    PaletteEntry *head;        /* +0x5F4 */
} PaletteObj;

typedef int (__stdcall *SetPaletteFn)(void *self, void *pal);

extern const char * __fastcall fn_4794e0(int hr);
extern void __cdecl fn_45b2b0(int level, const char *fmt, const char *msg);
extern const char g_004b7a88[];

int __fastcall t_465f50(PaletteObj *obj, int key, void *pal)
{
    PaletteEntry *e;
    int hr;
    void *pcom;

    if (obj == 0 || key == 0 || pal == 0)
        return 0;

    e = obj->head;
    while (e != 0) {
        if (e->key == key) {
            pcom = e->palette;
            hr = ((SetPaletteFn *)*(void **)pcom)[0x1f](pcom, pal);
            if (hr != 0)
                fn_45b2b0(0, g_004b7a88, fn_4794e0(hr));
            return 1;
        }
        e = e->next;
    }

    return 0;
}
