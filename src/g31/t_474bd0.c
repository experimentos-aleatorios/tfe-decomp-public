/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00474bd0..0x00474f30 (TU 31, 854 B code / 864 B span, 51 relocs).
 * - Semantics: Loads IMAGEHLP.DLL, resolves MapDebugInformation / UnmapDebugInformation,
 *   maps executable debug info, extracts .text/.data virtual sizes into g_00546b5c/g_00546b58,
 *   parses COFF symbols via fn_475020, copies linenumbers & FPO entries into LocalAlloc buffers
 *   on g_00a81da0, unmaps, and frees library.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <string.h>

#pragma intrinsic(memset, memcpy, strcmp)

typedef struct ImgSection {
    char name[8];
    unsigned int virtual_size;
    char pad0c[0x28 - 0x0c];
} ImgSection;

typedef struct CoffSym {
    char raw[18];
} CoffSym;

typedef struct CoffSymHdr {
    unsigned int num_syms;
    unsigned int lva_first_sym;
    unsigned int num_linenums;
    unsigned int lva_first_linenum;
} CoffSymHdr;

typedef struct ImgDebugInfo {
    char pad00[0x18];
    unsigned int image_base;
    char pad1c[4];
    unsigned int num_sections;
    ImgSection *sections;
    char pad28[0x40 - 0x28];
    unsigned int num_fpo;
    void *fpo_entries;
    char pad48[4];
    CoffSymHdr *coff_syms;
} ImgDebugInfo;

typedef struct DebugState {
    unsigned int count;
    void *head;
    unsigned int base;
    unsigned int num_linenums;
    void *linenums;
    unsigned int num_fpo;
    void *fpo;
    char *buf;
} DebugState;

typedef ImgDebugInfo *(__stdcall *PFN_MapDebugInformation)(void *FileHandle, char *FileName, char *SymbolPath, unsigned int ImageBase);
typedef int (__stdcall *PFN_UnmapDebugInformation)(ImgDebugInfo *DebugInfo);

__declspec(dllimport) void *__stdcall LoadLibraryA(const char *lpLibFileName);
__declspec(dllimport) int __stdcall FreeLibrary(void *hLibModule);
__declspec(dllimport) void *__stdcall GetProcAddress(void *hModule, const char *lpProcName);
__declspec(dllimport) unsigned int __stdcall GetModuleFileNameA(void *hModule, char *lpFilename, unsigned int nSize);
__declspec(dllimport) void *__stdcall LocalAlloc(unsigned int uFlags, unsigned int uBytes);

extern DebugState g_00a81da0;
extern void *g_00a86128;
extern unsigned int g_00546b4c;
extern unsigned int g_00546b58;
extern unsigned int g_00546b5c;
extern int g_007a1238;

extern const char g_004bd91c[];
extern const char g_004bd904[];
extern const char g_004bd8f0[];
extern const char g_004bd8d8[];
extern const char g_004bd8ac[];
extern const char g_004bd8a4[];
extern const char g_004bd89c[];
extern const char g_004bd830[];
extern const char g_004bd814[];
extern const char g_004bd7f0[];
extern const char g_004bd7d4[];
extern const char g_004bd7b0[];
extern const char g_004bd788[];

extern int __cdecl fn_45b2b0(int a1, const char *msg);
extern void __cdecl fn_45b3c0(const char *fmt, ...);
extern int __fastcall fn_474b00(void);
extern int __fastcall fn_475020(DebugState *state, CoffSym *strtab, CoffSym *syms, unsigned int count, unsigned int base);

int __fastcall t_474bd0(void)
{
    void *hLib;
    PFN_MapDebugInformation pMap;
    PFN_UnmapDebugInformation pUnmap;
    char filename[256];
    ImgDebugInfo *dbg;
    unsigned int i;
    ImgSection *sec;
    CoffSymHdr *coff;
    CoffSym *syms;

    if (fn_474b00() != 0) {
        return 0;
    }

    hLib = LoadLibraryA(g_004bd91c);
    if (hLib == 0) {
        fn_45b3c0(g_004bd904);
        return 1;
    }

    pMap = (PFN_MapDebugInformation)GetProcAddress(hLib, g_004bd8f0);
    pUnmap = (PFN_UnmapDebugInformation)GetProcAddress(hLib, g_004bd8d8);
    if (!pMap || !pUnmap) {
        FreeLibrary(hLib);
        fn_45b2b0(0, g_004bd788);
        return 1;
    }

    memset(&g_00a81da0, 0, sizeof(g_00a81da0));
    if (fn_474b00() != 0) {
        FreeLibrary(hLib);
        return 1;
    }

    GetModuleFileNameA(g_00a86128, filename, 0xff);
    dbg = pMap(0, filename, 0, 0);
    if (dbg == 0) {
        fn_45b3c0(g_004bd8ac, filename);
        FreeLibrary(hLib);
        return 1;
    }

    sec = dbg->sections;
    for (i = 0; i < dbg->num_sections; i++) {
        if (strcmp(sec->name, g_004bd8a4) == 0) {
            g_00546b5c = sec->virtual_size;
        } else if (strcmp(sec->name, g_004bd89c) == 0) {
            g_00546b58 = sec->virtual_size;
        }
        sec++;
    }

    coff = dbg->coff_syms;
    if (coff == 0) {
        pUnmap(dbg);
        FreeLibrary(hLib);
        return 1;
    }

    syms = (CoffSym *)((char *)coff + coff->lva_first_sym);
    fn_475020(&g_00a81da0, syms + coff->num_syms, syms, coff->num_syms, dbg->image_base);

    g_00a81da0.num_linenums = coff->num_linenums;
    if (g_00a81da0.num_linenums == 0) {
        fn_45b3c0(g_004bd830);
    } else {
        g_00a81da0.linenums = LocalAlloc(0x40, g_00a81da0.num_linenums * 6);
        if (g_00a81da0.linenums == 0) {
            fn_45b2b0(0, g_004bd814);
            return 1;
        }
        g_00546b4c += g_00a81da0.num_linenums * 6;
        memcpy(g_00a81da0.linenums, (char *)coff + coff->lva_first_linenum, g_00a81da0.num_linenums * 6);
    }

    g_00a81da0.num_fpo = dbg->num_fpo;
    if (g_00a81da0.num_fpo == 0) {
        fn_45b3c0(g_004bd7f0);
    } else {
        g_00a81da0.fpo = LocalAlloc(0x40, g_00a81da0.num_fpo * 16);
        if (g_00a81da0.fpo == 0) {
            fn_45b2b0(0, g_004bd7d4);
            return 0;
        }
        g_00546b4c += g_00a81da0.num_fpo * 16;
        memcpy(g_00a81da0.fpo, dbg->fpo_entries, g_00a81da0.num_fpo * 16);
        g_00a81da0.buf = (char *)LocalAlloc(0x40, 0x800);
        if (g_00a81da0.buf == 0) {
            fn_45b2b0(0, g_004bd7b0);
            return 0;
        }
        g_00546b4c += 0x800;
        g_00a81da0.buf[0] = 0;
    }

    pUnmap(dbg);
    FreeLibrary(hLib);
    g_007a1238 = 1;
    return 1;
}
