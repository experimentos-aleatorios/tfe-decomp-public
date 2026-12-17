/*
 * src/g00/t_401620.c -- Clean C reconstruction of 0x00401620 (46 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00401620..0x00401650 (TU 0, GAME).
 * - Semantics: initializes display/buffer state via fn_458350(&g_004c6290, 0x22, &g_004c62b2, 0x22),
 *   then calls fn_458340(), fn_458300(NULL), fn_458470(NULL), and tail-calls fn_401570().
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned char g_004c6290[];
extern unsigned char g_004c62b2[];

extern void __fastcall fn_458350(void *dst, int size, const void *src, int count);
extern int __fastcall fn_458340(void);
extern void __fastcall fn_458300(void *p);
extern void *__fastcall fn_458470(void *p);
extern void __fastcall fn_401570(void);

void __fastcall t_401620(void)
{
    fn_458350(g_004c6290, 0x22, g_004c62b2, 0x22);
    fn_458340();
    fn_458300(0);
    fn_458470(0);
    fn_401570();
}
