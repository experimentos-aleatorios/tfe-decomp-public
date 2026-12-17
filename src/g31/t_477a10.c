/*
 * PORT NOTES:
 * - Function: t_477a10 @ 0x00477a10 (PC.EXE), __fastcall, ecx = object pointer p.
 * - Semantics: Reads v = *(DWORD*)((char*)p + 8), computes slot index idx = v * 7
 *   into DWORD table g_007a18b0. If the slot is already non-zero, returns.
 *   Otherwise marks the slot as 1 and appends p to the object pointer list
 *   g_005d9428 at index g_005db3e8, then increments g_005db3e8.
 * - Globals:
 *   - g_007a18b0[]: DWORD table at 0x007A18B0, indexed by idx (stride 7 DWORDs).
 *   - g_005db3e8: DWORD count/index at 0x005DB3E8.
 *   - g_005d9428[]: void* list at 0x005D9428.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c), wibo 1.2.0.
 * - Verification: 64/64 B span (53 B code), 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef unsigned long DWORD;

extern DWORD g_007a18b0[];
extern DWORD g_005db3e8;
extern void *g_005d9428[];

void __fastcall t_477a10(void *p)
{
    DWORD v = ((DWORD *)p)[2];
    DWORD idx = v * 7u;
    DWORD *slot = g_007a18b0 + idx;
    if (*slot == 0u) {
        DWORD n;
        *slot = 1u;
        n = g_005db3e8;
        g_005d9428[n] = p;
        g_005db3e8 = n + 1u;
    }
}
