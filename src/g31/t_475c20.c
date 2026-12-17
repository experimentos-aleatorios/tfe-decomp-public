/*
 * probes/r_475c20/READABLE.c -- Clean C reconstruction of 0x00475c20 (84 B + 12 B align = 96 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00475c20..0x00475c80 (TU 31, GAME).
 * - Semantics: Allocates a temporary 0x40-byte buffer via LocalAlloc(LMEM_ZEROINIT, size).
 *   On failure, reports "Cannot allocate memory in LS_CheckMem" via fn_45b2b0 and
 *   returns 1. Otherwise reads `size` bytes from the current process at `baseAddress`
 *   into the buffer via ReadProcessMemory, frees the buffer with LocalFree, and returns
 *   the ReadProcessMemory BOOL result.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef unsigned int SIZE_T;
typedef int BOOL;
typedef void *HANDLE;
typedef void *HLOCAL;
typedef void *LPVOID;
typedef const void *LPCVOID;

#define LMEM_ZEROINIT 0x40

extern const char g_004bdad8[];

extern HLOCAL (__stdcall *g_004aa0a4)(unsigned int uFlags, SIZE_T uBytes); /* LocalAlloc */
extern HANDLE (__stdcall *g_004aa088)(void); /* GetCurrentProcess */
extern BOOL (__stdcall *g_004aa0cc)(HANDLE hProcess, LPCVOID lpBaseAddress,
                                    LPVOID lpBuffer, SIZE_T nSize,
                                    SIZE_T *lpNumberOfBytesRead); /* ReadProcessMemory */
extern HLOCAL (__stdcall *g_004aa09c)(HLOCAL hMem); /* LocalFree */
extern void __cdecl fn_45b2b0(int code, const char *msg);

int __fastcall t_475c20(LPCVOID baseAddress, SIZE_T size)
{
    SIZE_T bytesRead;
    LPVOID buf;
    BOOL ok;

    buf = g_004aa0a4(LMEM_ZEROINIT, size);
    if (buf == 0) {
        fn_45b2b0(0, g_004bdad8);
        return 1;
    }

    ok = g_004aa0cc(g_004aa088(), baseAddress, buf, size, &bytesRead);
    g_004aa09c(buf);
    return ok;
}
