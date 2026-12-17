/* PORT NOTES
 * - Target: PC.EXE VA 0x0045c320..0x0045c3a0 (128 B), TU 27 (GAME).
 * - Semantics: Stores low bit of flag, resets globals, runs init sequence,
 *   calls fn_471e70(0,0,g_00a86134,g_00a86138), conditionally fn_46b250,
 *   then fn_46bf20/fn_471cd0 and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
extern int g_00546b44;
extern int g_00a86134;
extern int g_00a86138;
extern int g_00a866dc;
extern int g_00a86704;
extern int g_00a8674c;

extern void __fastcall fn_458300(void);
extern void __fastcall fn_45b400(void);
extern int __fastcall fn_45e9f0(void *arg);
extern void __fastcall fn_46b250(void);
extern int __fastcall fn_46bf20(void);
extern void __fastcall fn_46c260(void);
extern void __fastcall fn_471cd0(void);
extern void __fastcall fn_471e70(int a, int b, int c, int d);
extern void __fastcall fn_471eb0(void);
extern void __fastcall fn_471fa0(void);
extern void __fastcall fn_4723f0(void);

int __fastcall t_45c320(void *arg, int flag)
{
    flag = flag & 0xFF;
    {
        unsigned char c = (unsigned char)flag;
        g_00546b44 = c & 1;
    }
    g_00a8674c = 0;
    g_00a86704 = 2;
    fn_4723f0();
    fn_458300();
    fn_471fa0();
    fn_45e9f0(arg);
    fn_45b400();
    fn_46c260();
    fn_471eb0();
    fn_471e70(0, 0, g_00a86134, g_00a86138);
    if (g_00a866dc == 0) {
        fn_46b250();
    }
    fn_46bf20();
    fn_471cd0();
    return 1;
}
