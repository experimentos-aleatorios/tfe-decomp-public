/*
 * probes/r_4507e0/READABLE.c -- Clean C reconstruction of 0x004507e0 (62 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004507e0..0x00450820 (GAME/TU26). `__fastcall t_4507e0(void* p)` (thiscall-like via ecx in original).
 * - Semantics: reads u32 at p+0x44; increments u16 at p+0x16 by 8; sets u16 at p+0x1A = 2; calls fn_424b60(p+0x14, 7, v44, 0); calls fn_42e740((int)g_00a37c76, 0x2666, 2, 0); sets u16 at p+0x02 = 0.
 * - Callees: fn_424b60 (0x424b60), fn_42e740 (0x42e740). External: g_00a37c76 (short).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0. Verification: screen PASS (differing=0), lawcheck CLEAN, verify --plant OK.
 */

typedef unsigned short u16;
typedef unsigned int u32;

extern void __fastcall fn_424b60(void *a, unsigned int b, u32 c, int d);
extern void __fastcall fn_42e740(int a, unsigned int b, int c, int d);
extern short g_00a37c76;

void __fastcall t_4507e0(void *p)
{
    unsigned char *base = (unsigned char *)p;
    u32 v44;

    v44 = *(u32 *)(base + 0x44);
    *(u16 *)(base + 0x16) = (u16)(*(u16 *)(base + 0x16) + 8);
    *(u16 *)(base + 0x1A) = 2;
    fn_424b60(base + 0x14, 7, v44, 0);

    fn_42e740((int)g_00a37c76, 0x2666, 2, 0);

    *(u16 *)(base + 0x2) = 0;
}
