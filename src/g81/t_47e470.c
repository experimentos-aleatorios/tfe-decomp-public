/*
 * probes/r_47e470/READABLE.c -- Clean C reconstruction of 0x0047e470 (1536 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047e470..0x0047ea70 (TU 81, GAME, 1525 B code / 1536 B span).
 * - Semantics: Load GLIDE2X.DLL; on success resolve every Glide entry point
 *   through KERNEL32!GetProcAddress, storing each into its global function
 *   pointer. If any lookup fails, free the library and return 0; otherwise
 *   return 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - IAT: FreeLibrary, GetProcAddress, LoadLibraryA declared __declspec(dllimport)
 *   __stdcall so GetProcAddress is hoisted into esi across the lookups.
 */

typedef void *HMODULE;

extern HMODULE g_007bcefc;
__declspec(dllimport) int __stdcall FreeLibrary(HMODULE hLibModule);
__declspec(dllimport) void * __stdcall GetProcAddress(HMODULE hModule, const char *lpProcName);
__declspec(dllimport) HMODULE __stdcall LoadLibraryA(const char *lpLibFileName);

extern const char g_004c0374[];
extern const char g_004c0388[];
extern const char g_004c039c[];
extern const char g_004c03ac[];
extern const char g_004c03c4[];
extern const char g_004c03d4[];
extern const char g_004c03e4[];
extern const char g_004c03f8[];
extern const char g_004c040c[];
extern const char g_004c0428[];
extern const char g_004c0440[];
extern const char g_004c045c[];
extern const char g_004c046c[];
extern const char g_004c0488[];
extern const char g_004c049c[];
extern const char g_004c04b4[];
extern const char g_004c04c8[];
extern const char g_004c04dc[];
extern const char g_004c04ec[];
extern const char g_004c0504[];
extern const char g_004c0518[];
extern const char g_004c0528[];
extern const char g_004c0538[];
extern const char g_004c054c[];
extern const char g_004c0560[];
extern const char g_004c0574[];
extern const char g_004c0588[];
extern const char g_004c0598[];
extern const char g_004c05b4[];
extern const char g_004c05c8[];
extern const char g_004c05d8[];
extern const char g_004c05ec[];
extern const char g_004c0600[];
extern const char g_004c061c[];
extern const char g_004c0630[];
extern const char g_004c0644[];
extern const char g_004c0654[];
extern const char g_004c066c[];
extern const char g_004c067c[];

extern void *g_00a7b320;
extern void *g_00a7b324;
extern void *g_00a7b328;
extern void *g_00a7b32c;
extern void *g_00a7b330;
extern void *g_00a7b334;
extern void *g_00a7b338;
extern void *g_00a7b33c;
extern void *g_00a7b340;
extern void *g_00a7b344;
extern void *g_00a7b348;
extern void *g_00a7b34c;
extern void *g_00a7b350;
extern void *g_00a7b354;
extern void *g_00a7b358;
extern void *g_00a7b35c;
extern void *g_00a7b360;
extern void *g_00a7b364;
extern void *g_00a7b368;
extern void *g_00a7b36c;
extern void *g_00a7b370;
extern void *g_00a7b374;
extern void *g_00a7b378;
extern void *g_00a7b37c;
extern void *g_00a7b380;
extern void *g_00a7b384;
extern void *g_00a7b388;
extern void *g_00a7b38c;
extern void *g_00a7b390;
extern void *g_00a7b394;
extern void *g_00a7b398;
extern void *g_00a7b39c;
extern void *g_00a7b3a0;
extern void *g_00a7b3a4;
extern void *g_00a7b3a8;
extern void *g_00a7b3ac;
extern void *g_00a7b3b0;
extern void *g_00a7b3b4;

int __cdecl t_47e470(void)
{
    HMODULE h;
    void *p;

    h = LoadLibraryA(g_004c067c);
    g_007bcefc = h;
    if (h == 0) {
        return 0;
    }

    p = GetProcAddress(h, g_004c066c);
    g_00a7b3b4 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0654);
    g_00a7b328 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0644);
    g_00a7b320 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0630);
    g_00a7b324 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c061c);
    g_00a7b39c = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0600);
    g_00a7b354 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c05ec);
    g_00a7b35c = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c05d8);
    g_00a7b374 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c05c8);
    g_00a7b330 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c05b4);
    g_00a7b388 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0598);
    g_00a7b33c = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0588);
    g_00a7b3a8 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0574);
    g_00a7b364 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0560);
    g_00a7b3ac = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c054c);
    g_00a7b3a0 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0538);
    g_00a7b3b0 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0528);
    g_00a7b334 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0518);
    g_00a7b37c = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0504);
    g_00a7b36c = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c04ec);
    g_00a7b34c = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c04dc);
    g_00a7b3a4 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c04c8);
    g_00a7b338 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c04b4);
    g_00a7b368 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c049c);
    g_00a7b340 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0488);
    g_00a7b378 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c046c);
    g_00a7b394 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c045c);
    g_00a7b348 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0440);
    g_00a7b384 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0428);
    g_00a7b398 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c040c);
    g_00a7b390 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c03f8);
    g_00a7b380 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c03e4);
    g_00a7b38c = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c03d4);
    g_00a7b344 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c03c4);
    g_00a7b32c = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c03ac);
    g_00a7b370 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c039c);
    g_00a7b358 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0388);
    g_00a7b360 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    p = GetProcAddress(g_007bcefc, g_004c0374);
    g_00a7b350 = p;
    if (p == 0) { FreeLibrary(g_007bcefc); return 0; }

    return 1;
}
