/*
 * probes/r_454650/cand.c -- Clean C reconstruction of 0x00454650
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00454650..0x0045469f (TU 26, 78 B code / 80 B span).
 * - Semantics: Initializes globals: sets g_004c6918=2, g_004c691c=0,
 *   zeroes 5000 8-byte TextureEntry entries at g_004c6920, fills 0xFFFF dwords at
 *   g_004d0560 with -1. Contiguous thunk at 0x00454690 registers fn_4546a0
 *   with atexit.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */

#pragma code_seg(".text")

typedef struct TextureEntry {
    void *texture;
    int unknown;
} TextureEntry;

extern int g_004c6918;
extern int g_004c691c;
extern TextureEntry g_004c6920[];
extern int g_004d0560[];

extern int __cdecl atexit(void (__cdecl *)(void));
extern void __cdecl fn_4546a0(void);

void __fastcall t_454650(void)
{
    int i;
    TextureEntry *p;

    g_004c6918 = 2;
    g_004c691c = 0;

    p = g_004c6920;
    for (i = 0x1388; i != 0; i--) {
        p->texture = 0;
        p->unknown = 0;
        p++;
    }

    for (i = 0; i < 0xFFFF; i++) {
        g_004d0560[i] = -1;
    }
}

void __cdecl t_454690(void)
{
    atexit(fn_4546a0);
}
