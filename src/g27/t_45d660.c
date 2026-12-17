/*
 * probes/r_45d660/READABLE.c -- Clean C reconstruction of 0x0045d660
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045d660..0x0045d6c3 (99 B code / 112 B span, TU 27).
 * - Semantics: Loads a "BMAP" Win32 resource by name from module handle
 *   g_00a86128, locks it, and parses it via fn_476320 (ctx=g_00a86160,
 *   edx=0, data, param) and fn_476350 (ecx=0, data, param). Stores the
 *   fn_476350 result at offset +0x18 of the object returned by fn_476320,
 *   frees the resource handle, and returns the object. Returns NULL when
 *   LoadResource fails.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B (99 B code), 0 differing bytes, 10 relocs,
 *   lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef void *HRSRC;
typedef void *HGLOBAL;

extern void *g_00a86128;
extern unsigned char g_00a86160[];
extern const char g_004b6a64[];

extern HRSRC (__stdcall *g_004aa058)(void *hModule, const char *lpName, const char *lpType);
extern HGLOBAL (__stdcall *g_004aa05c)(void *hModule, HRSRC hResInfo);
extern void *(__stdcall *g_004aa0f8)(HGLOBAL hResData);
extern int (__stdcall *g_004aa1a0)(HGLOBAL hResData);

extern void *__fastcall fn_476320(void *ctx, int a, void *data, void *param);
extern void *__fastcall fn_476350(void *ctx, void *data, void *param);

void *__fastcall t_45d660(const char *name, void *param)
{
    HRSRC hrsrc;
    HGLOBAL hglob;
    void *data;
    void *obj;

    hrsrc = g_004aa058(g_00a86128, name, g_004b6a64);
    hglob = g_004aa05c(g_00a86128, hrsrc);
    if (hglob == 0)
        return 0;

    data = g_004aa0f8(hglob);
    obj = fn_476320(g_00a86160, 0, data, param);
    *((void **)((char *)obj + 0x18)) = fn_476350(0, data, param);
    g_004aa1a0(hglob);
    return obj;
}
