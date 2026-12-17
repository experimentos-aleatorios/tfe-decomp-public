/*
 * probes/r_45a0b0/READABLE.c -- Clean C reconstruction of 0x0045a0b0 (192 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a0b0..0x0045a170 (TU 26, GAME).
 * - Semantics: Formats a filename "%s.%d" from "default" and g_004b5fa0, opens
 *   it via fn_45af10, queries size via fn_45b280, clamps to requested size,
 *   reads via fn_45af50/fn_45b140, closes via fn_45b0e0. Returns bytes read or 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 192/192 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_004b5fa0;
extern const char g_004b5ea0[];
extern const char g_004b5fa4[];

extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);
extern int __fastcall fn_45af10(void *obj);
extern int __fastcall fn_45b280(void *obj);
extern void *__fastcall fn_45af50(void *obj, int param);
extern int __fastcall fn_45b140(void *handle, void *dst, int size);
extern void __fastcall fn_45b0e0(void *handle);

int __fastcall t_45a0b0(void *dst, int size)
{
    char buf[256];
    void *handle;
    int n;

    if (g_004b5fa0 == -1)
        return 0;

    fn_49c8f0(buf, g_004b5fa4, g_004b5ea0, g_004b5fa0);

    if (dst == 0)
        return 0;
    if (size <= 0)
        return 0;

    if (!fn_45af10(buf))
        return 0;

    n = fn_45b280(buf);
    if (n == 0)
        return 0;

    if (n > size)
        n = size;

    handle = fn_45af50(buf, 0x8000);
    n = fn_45b140(handle, dst, n);
    fn_45b0e0(handle);
    return n;
}
