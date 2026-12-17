/*
 * src/g26/t_45ae30.c -- Clean C reconstruction of 0x0045ae30 (80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ae30..0x0045ae80 (TU 26, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

/*
 * probes/r_45ae30/cand.c -- Clean C reconstruction of 0x0045ae30 (79 B code / 80 B span)
 */

typedef struct Obj45ae30 {
    int state;
    unsigned char pad4[0xFC];
    void (__fastcall *fn100)(void);
    unsigned char pad104[4];
    void (__fastcall *fn108)(void);
} Obj45ae30;

extern int g_00546ae4;
extern Obj45ae30 *g_005ea754;

extern int __fastcall fn_46c120(void);
extern void __fastcall fn_45a550(void);
extern void __fastcall fn_45e870(int ms);
extern int __fastcall fn_46c720(void);
extern void __fastcall fn_45c480(int arg);

void __fastcall t_45ae30(void)
{
    fn_46c120();
    if (g_00546ae4 != 0) {
        fn_45a550();
    }

    if (g_005ea754->state == 3) {
        fn_45e870(2000);
    }

    g_005ea754->fn108();

    if (g_005ea754->state == 3) {
        g_005ea754->fn100();
    }

    fn_46c720();
    fn_45c480(0);
}
