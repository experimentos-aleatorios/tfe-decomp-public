/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0045ad90..0x0045ae00 (99 B code + 13 B nop padding = 112 B span)
 * Init sequence: fn_470d00, register g_007a0860 via fn_4642a0(g_005ea388,...),
 * if !g_00546aec: fn_470680, register g_005e9dd0, if !g_00546af0: fn_470540,
 * register g_007a06e0, fn_46f9d0, register g_0069e288.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#pragma warning(disable:4234)

extern int g_00546aec;
extern int g_00546af0;
extern char g_005ea388[];
extern char g_005e9dd0[];
extern char g_0069e288[];
extern char g_007a06e0[];
extern char g_007a0860[];

extern void __fastcall fn_470d00(void);
extern void __fastcall fn_470680(void);
extern void __fastcall fn_470540(void);
extern void __fastcall fn_46f9d0(void);

typedef struct { void *p; } ArgPtr;
extern int __fastcall fn_4642a0(void *self, ArgPtr arg);

void __fastcall t_45ad90(void)
{
    ArgPtr a;
    fn_470d00();
    a.p = g_007a0860;
    fn_4642a0(g_005ea388, a);
    if (g_00546aec == 0) {
        fn_470680();
        a.p = g_005e9dd0;
        fn_4642a0(g_005ea388, a);
        if (g_00546af0 == 0) {
            fn_470540();
            a.p = g_007a06e0;
            fn_4642a0(g_005ea388, a);
            fn_46f9d0();
            a.p = g_0069e288;
            fn_4642a0(g_005ea388, a);
        }
    }
}
