/* PORT NOTES:
 * Target: PC.EXE VA 0x0046fc30..0x0046fce0 (161 B code / 176 B span), TU 30, GAME.
 * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 * Packed span: t_46fc30 + t_46fc60 in same .text section (/Gy avoided via EXTRA_FLAGS).
 *
 * t_46fc30: __fastcall(ECX=this) destructor-like cleanup.
 *   Frees field+0x18 and +0x1c via CRT free (fn_49d1f0) if non-null,
 *   then tail-calls base cleanup fn_45ee00(this).
 *
 * t_46fc60: __cdecl dispatch.
 *   Calls fn_47e390(&g_007a0560), sets g_007a0850=1, calls fn_462200().
 *   Switches on g_007a0854: 1 -> MessageBoxA+TerminateProcess+ExitProcess, return 1;
 *   2 -> fn_47e1b0()+ShowWindow(g_00a86130,6), return 1; else return 0.
 */
#include <stdlib.h>

typedef struct Obj46fc30 {
    char pad[0x18];
    void *field18;
    void *field1c;
} Obj46fc30;

extern void __cdecl fn_49d1f0(void *p);
extern void __fastcall fn_45ee00(void *self);
extern void __stdcall fn_47e390(void *p);
extern void __cdecl fn_462200(void);
extern void __cdecl fn_47e1b0(void);

extern int g_007a0850;
extern int g_007a0854;
extern void *g_00a86130;
extern char g_007a0560[];

extern char g_004b8c04[];
extern char g_004b8c90[];

extern int (__stdcall *g_004aa088)(void);
extern void (__stdcall *g_004aa08c)(unsigned int);
extern void (__stdcall *g_004aa090)(void *, unsigned int);
extern int (__stdcall *g_004aa1dc)(void *, int);
extern int (__stdcall *g_004aa24c)(void *, const char *, const char *, unsigned int);

void __fastcall t_46fc30(Obj46fc30 *self)
{
    if (self == 0) {
        return;
    }
    if (self->field18 != 0) {
        fn_49d1f0(self->field18);
    }
    if (self->field1c != 0) {
        fn_49d1f0(self->field1c);
    }
    fn_45ee00(self);
}

int __cdecl t_46fc60(void)
{
    fn_47e390(&g_007a0560[0]);
    g_007a0850 = 1;
    fn_462200();

    switch (g_007a0854) {
    case 1:
        g_004aa24c(0, g_004b8c04, g_004b8c90, 0x10u);
        g_004aa090((void *)g_004aa088(), 0);
        g_004aa08c(0);
        return 1;
    case 2:
        fn_47e1b0();
        g_004aa1dc(g_00a86130, 6);
        return 1;
    default:
        return 0;
    }
}
