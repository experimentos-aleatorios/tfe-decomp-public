/* PORT NOTES:
 * TU 31, PC.EXE VA 0x00475c80..0x00475fe0.
 * __fastcall(ecx=outDxLevel, edx=outPlatform)
 */
#include <string.h>
#pragma intrinsic(memset)

typedef unsigned long DWORD;
typedef int BOOL;
typedef void *HMODULE;
typedef void *FARPROC;
typedef long HRESULT;

typedef struct OSVERSIONINFOA_t {
    DWORD dwOSVersionInfoSize;
    DWORD dwMajorVersion;
    DWORD dwMinorVersion;
    DWORD dwBuildNumber;
    DWORD dwPlatformId;
    char szCSDVersion[128];
} OSVERSIONINFOA_t;

__declspec(dllimport) BOOL __stdcall GetVersionExA(OSVERSIONINFOA_t *);
__declspec(dllimport) HMODULE __stdcall LoadLibraryA(const char *);
__declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE, const char *);
__declspec(dllimport) BOOL __stdcall FreeLibrary(HMODULE);
__declspec(dllimport) void __stdcall OutputDebugStringA(const char *);

extern const char g_004b78b4[];
extern const char g_004bdb88[];
extern const char g_004bdbbc[];
extern const char g_004bdbf0[];
extern const char g_004bdbd0[];
extern const char g_004bdb94[];
extern const char g_004bdb68[];
extern const char g_004bdb50[];
extern const char g_004bdb38[];
extern const char g_004bdb1c[];
extern const char g_004bdb00[];
extern const unsigned char g_004aa570[];
extern const unsigned char g_004aa650[];

void __fastcall t_475c80(int *outDxLevel, int *outPlatform)
{
    HMODULE hDD;
    OSVERSIONINFOA_t osvi;
    DWORD ddCaps[27];
    void *pDD;
    void *pDDUnk;
    void *pDD2;
    FARPROC pfn;
    void *pResult;
    HMODULE hDI;
    void **vt;
    HRESULT hr;

    pDD = 0;
    pDD2 = 0;
    pDDUnk = 0;
    pResult = 0;
    osvi.dwOSVersionInfoSize = 0x94;

    if (GetVersionExA(&osvi) == 0) {
        *outDxLevel = 0;
        *outPlatform = 0;
        return;
    }

    if (osvi.dwPlatformId == 2) {
        *outPlatform = 2;
        if (osvi.dwMajorVersion < 4) {
            *outPlatform = 0;
            return;
        }
        if (osvi.dwMajorVersion == 4) {
            *outDxLevel = 0x200;
            hDI = LoadLibraryA(g_004bdbf0);
            if (hDI == 0) {
                OutputDebugStringA(g_004bdbd0);
                return;
            }
            pfn = GetProcAddress(hDI, g_004bdbbc);
            FreeLibrary(hDI);
            if (pfn == 0) {
                OutputDebugStringA(g_004bdb94);
                return;
            }
            *outDxLevel = 0x300;
            return;
        }
        *outDxLevel = 0x501;
        return;
    }

    *outPlatform = 1;
    if ((osvi.dwBuildNumber & 0xFFFFu) > 0x549u) {
        *outDxLevel = 0x501;
        return;
    }

    hDD = LoadLibraryA(g_004bdb88);
    if (hDD == 0) {
        *outDxLevel = 0;
        *outPlatform = 0;
        FreeLibrary(hDD);
        return;
    }

    pfn = GetProcAddress(hDD, g_004b78b4);
    if (pfn == 0) {
        *outDxLevel = 0;
        *outPlatform = 0;
        FreeLibrary(hDD);
        OutputDebugStringA(g_004bdb68);
        return;
    }

    hr = ((HRESULT (__stdcall *)(void *, void **, void *))pfn)(0, &pDD, 0);
    if (hr < 0) {
        *outDxLevel = 0;
        *outPlatform = 0;
        FreeLibrary(hDD);
        OutputDebugStringA(g_004bdb50);
        return;
    }

    *outDxLevel = 0x100;
    vt = *(void ***)pDD;
    hr = ((HRESULT (__stdcall *)(void *, const void *, void **))vt[0])(pDD, g_004aa650, &pDD2);
    if (hr < 0) {
        ((void (__stdcall *)(void *))(*(void ***)pDD)[2])(pDD);
        FreeLibrary(hDD);
        OutputDebugStringA(g_004bdb38);
        return;
    }

    ((void (__stdcall *)(void *))(*(void ***)pDD2)[2])(pDD2);
    *outDxLevel = 0x200;

    hDI = LoadLibraryA(g_004bdbf0);
    if (hDI == 0) {
        OutputDebugStringA(g_004bdbd0);
        ((void (__stdcall *)(void *))(*(void ***)pDD)[2])(pDD);
        FreeLibrary(hDD);
        return;
    }

    pfn = GetProcAddress(hDI, g_004bdbbc);
    FreeLibrary(hDI);
    if (pfn == 0) {
        FreeLibrary(hDD);
        ((void (__stdcall *)(void *))(*(void ***)pDD)[2])(pDD);
        OutputDebugStringA(g_004bdb94);
        return;
    }

    memset(ddCaps, 0, 0x6c);
    *outDxLevel = 0x300;
    ddCaps[0] = 0x6c;
    ddCaps[1] = 1;
    ddCaps[26] = 0x200;

    vt = *(void ***)pDD;
    hr = ((HRESULT (__stdcall *)(void *, DWORD, DWORD))vt[20])(pDD, 0, 8);
    if (hr < 0) {
        ((void (__stdcall *)(void *))(*(void ***)pDD)[2])(pDD);
        FreeLibrary(hDD);
        *outDxLevel = 0;
        OutputDebugStringA(g_004bdb1c);
        return;
    }

    vt = *(void ***)pDD;
    hr = ((HRESULT (__stdcall *)(void *, DWORD *, void **, void *))vt[6])(pDD, ddCaps, &pDDUnk, 0);
    if (hr < 0) {
        ((void (__stdcall *)(void *))(*(void ***)pDD)[2])(pDD);
        FreeLibrary(hDD);
        *outDxLevel = 0;
        OutputDebugStringA(g_004bdb00);
        return;
    }

    vt = *(void ***)pDDUnk;
    hr = ((HRESULT (__stdcall *)(void *, const unsigned char *, void **))vt[0])(pDDUnk, g_004aa570, &pResult);
    if (hr < 0) {
        ((void (__stdcall *)(void *))(*(void ***)pDD)[2])(pDD);
        FreeLibrary(hDD);
    } else {
        *outDxLevel = 0x500;
        ((void (__stdcall *)(void *))(*(void ***)pDDUnk)[2])(pDDUnk);
        ((void (__stdcall *)(void *))(*(void ***)pDD)[2])(pDD);
        FreeLibrary(hDD);
    }
}
