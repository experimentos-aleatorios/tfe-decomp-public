/*
 * t_484e10.c -- Clean C reconstruction of 0x00484e10
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00484e10..0x00484e50 (50 B code / 64 B span).
 * - Semantics: Dispatches fn_484d50 twice on context p1 with flags 0 and 1,
 *   passing format/table pointers g_004aa660 and g_004aa760 along with p2, p3.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_484d50(void *p1, int flag, const char *fmt, void *p2, void *p3);
extern const char g_004aa660[];
extern const char g_004aa760[];

void __fastcall t_484e10(void *p1, void *p2, void *p3)
{
    fn_484d50(p1, 0, g_004aa660, p2, p3);
    fn_484d50(p1, 1, g_004aa760, p2, p3);
}
