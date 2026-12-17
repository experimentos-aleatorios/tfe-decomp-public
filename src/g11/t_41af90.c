/*
 * probes/r_41af90/READABLE.c -- Clean C reconstruction of 0x0041af90
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041af90 (TU 11, GAME region), 331 B code / 336 B span.
 * - Semantics: calls fn_458300, initializes 8 handles via fn_458310
 *   (fastcall ecx/edx + 2 stack args), stores results to g_00a5c640..g_00a5c65c,
 *   then calls fn_458300(0) (stub takes 0 in ecx here), fn_458320(), fn_458300(),
 *   releases the 8 handles via fn_458320, and tail-jmps to fn_458300.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a5c640;
extern int g_00a5c644;
extern int g_00a5c648;
extern int g_00a5c64c;
extern int g_00a5c650;
extern int g_00a5c654;
extern int g_00a5c658;
extern int g_00a5c65c;

extern void __fastcall fn_458300(void);
extern int __fastcall fn_458310(int ecx_arg, int edx_arg, int stack1, int stack2);
extern int __fastcall fn_458320(int ecx_arg);

void __fastcall t_41af90(void)
{
    fn_458300();
    g_00a5c640 = fn_458310(0xF4000001, 4, 0x2000, 0);
    g_00a5c644 = fn_458310(0xF4000001, 0x8000, 0x2000, 0);
    g_00a5c648 = fn_458310(0xF4000001, 0x100, 0x2000, 0);
    g_00a5c64c = fn_458310(0xF4000001, 0x2000, 0x2000, 0);
    g_00a5c650 = fn_458310(0xF0000011, 4, 0x2000, 0);
    g_00a5c654 = fn_458310(0xF0000011, 0x8000, 0x2000, 0);
    g_00a5c658 = fn_458310(0xF0000011, 0x100, 0x2000, 0);
    g_00a5c65c = fn_458310(0xF0000011, 0x2000, 0x2000, 0);
    ((void (__fastcall *)(int))fn_458300)(0);
    ((int (__fastcall *)(void))fn_458320)();
    fn_458300();
    fn_458320(g_00a5c640);
    fn_458320(g_00a5c644);
    fn_458320(g_00a5c648);
    fn_458320(g_00a5c64c);
    fn_458320(g_00a5c650);
    fn_458320(g_00a5c654);
    fn_458320(g_00a5c658);
    fn_458320(g_00a5c65c);
    fn_458300();
}
