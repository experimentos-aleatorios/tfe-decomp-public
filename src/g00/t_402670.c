/*
 * src/g00/t_402670.c -- Clean C reconstruction of 0x00402670 (41 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00402670..0x004026a0 (TU 0, GAME). Single direct caller.
 * - Semantics: Calls fn_458350(g_004c62d8, 0x22, g_004c62fa, 0x22), then fn_458340(),
 *   fn_458300(0), and tail-calls fn_458470(0). Global buffers at 0x004c62d8 / 0x004c62fa.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern char g_004c62d8[];
extern char g_004c62fa[];

extern void __fastcall fn_458350(void *a, int b, void *c, int d);
extern void __fastcall fn_458340(void);
extern void __fastcall fn_458300(int x);
extern void __fastcall fn_458470(int x);

void __fastcall t_402670(void)
{
    fn_458350(g_004c62d8, 0x22, g_004c62fa, 0x22);
    fn_458340();
    fn_458300(0);
    fn_458470(0);
}
