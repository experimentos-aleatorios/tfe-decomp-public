/*
 * probes/r_46fb90/cand.c -- Clean C reconstruction of 0x0046fb90 (111 B + 1 B nop = 112 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046fb90..0x0046fc00 (TU 30, GAME).
 * - Semantics: Allocate a cache buffer for a given tier/index (ecx).
 *   If ecx==1 and g_004b8bb0 < 2, return NULL. Otherwise query range
 *   via fn_47e150/fn_47e170 (low/high), cap size to 0x200000, allocate
 *   0x20 bytes via fn_45ec00, init cache via fn_47eac0(tag="Cache",
 *   param3=0x400). On failure free via fn_45ee00 and return NULL.
 * - Globals: g_004b8bb0 (int), g_004b8bd4 ("Cache" string).
 * - Callees: fn_45ec00, fn_45ee00, fn_47e150, fn_47e170, fn_47eac0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_004b8bb0;
extern const char g_004b8bd4[];

extern void *__fastcall fn_45ec00(int size);
extern void __fastcall fn_45ee00(void *p);
extern unsigned int __stdcall fn_47e150(int idx);
extern unsigned int __stdcall fn_47e170(int idx);
extern int __fastcall fn_47eac0(void *obj, unsigned int lo, unsigned int hi, unsigned int param3, int idx, const char *tag);

void *__fastcall t_46fb90(int idx)
{
    unsigned int lo;
    unsigned int hi;
    void *obj;

    if (idx == 1 && g_004b8bb0 < 2) {
        return 0;
    }

    hi = fn_47e170(idx);
    lo = fn_47e150(idx);

    if ((int)(hi - lo) > 0x200000) {
        hi = lo + 0x200000u;
    }

    obj = fn_45ec00(0x20);
    if (fn_47eac0(obj, lo, hi, 0x400, idx, g_004b8bd4)) {
        return obj;
    }

    fn_45ee00(obj);
    return 0;
}
