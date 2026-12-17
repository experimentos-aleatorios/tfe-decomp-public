/*
 * probes/r_476ce0/READABLE.c -- Clean C reconstruction of 0x00476ce0 (92 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00476ce0..0x00476d40 (TU 31).
 * - Fastcall inputs: `index` (ECX) selects the slot, `size` (EDX) is the byte
 *   count passed to GlobalAlloc(GMEM_FIXED, size). The handle is stored in
 *   g_007a1560[index] and locked into g_007a1240[index]. Returns the locked
 *   pointer; on lock failure frees a non-null handle, clears both slots, and
 *   returns null.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 span bytes, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef void *HGLOBAL;
typedef void *LPVOID;
typedef unsigned int UINT;

__declspec(dllimport) HGLOBAL __stdcall GlobalAlloc(UINT uFlags, UINT dwBytes);
__declspec(dllimport) LPVOID  __stdcall GlobalLock(HGLOBAL hMem);
__declspec(dllimport) HGLOBAL __stdcall GlobalFree(HGLOBAL hMem);

#define GMEM_FIXED 0

extern HGLOBAL g_007a1560[];
extern LPVOID  g_007a1240[];

LPVOID __fastcall t_476ce0(int index, UINT size)
{
    LPVOID ptr;

    g_007a1560[index] = GlobalAlloc(GMEM_FIXED, size);
    if (g_007a1560[index] != 0) {
        g_007a1240[index] = GlobalLock(g_007a1560[index]);
    }

    ptr = g_007a1240[index];
    if (ptr == 0) {
        if (g_007a1560[index] != 0) {
            GlobalFree(g_007a1560[index]);
        }
        g_007a1560[index] = 0;
        g_007a1240[index] = 0;
        return 0;
    }

    return ptr;
}
