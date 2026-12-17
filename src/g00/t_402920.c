/* Probe candidate for 0x00402920 (TU 0).
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00402920..0x004029c0 (TU 0, GAME).
 * - Semantics: Calls fn_457140(0), fn_458470(2), dispatches through
 *   fn_454bf0/fn_454bd0/fn_456d70 using globals, toggles g_004c632c/
 *   g_004c6330 between 0 and 1, tail-calls fn_454cc0.
 * - Packed span includes t_4029b0; use /Og/Oi/Ot/Oy/Ob1/Gs/Gf instead of /O2.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c).
 * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */

typedef struct DrawBufOT {
    unsigned char data[0x100];
} DrawBufOT;

typedef struct Obj454BF0 {
    unsigned char data[0x18];
    unsigned char b18;
    unsigned char b19;
    unsigned char b1a;
    unsigned char b1b;
    unsigned char rest[0x40];
} Obj454BF0;

extern char g_00a701e0[];
extern char g_00a6a980[];
extern int g_004c632c;
extern int g_004c6330;
extern int g_004c633c;
extern DrawBufOT g_00a702a0[];

extern void __fastcall fn_457140(int a);
extern void *__fastcall fn_458470(void *p);
extern Obj454BF0 *__fastcall fn_454bf0(Obj454BF0 *src);
extern void __fastcall fn_454bd0(void *p);
extern void __fastcall fn_456d70(void *p);
extern void __fastcall fn_454cc0(void *p, int n);

void __fastcall t_402920(void)
{
    int v;
    int cur;

    fn_457140(0);
    fn_458470((void *)2);
    fn_454bf0((Obj454BF0 *)(g_00a701e0 + 92 * g_004c6330));
    fn_454bd0(g_00a6a980 + 20 * g_004c632c);
    fn_456d70(&g_00a702a0[g_004c6330]);

    if (g_004c632c != 0) {
        g_004c632c = 0;
        g_004c6330 = 0;
    } else {
        g_004c632c = 1;
        g_004c6330 = 1;
    }
    v = g_004c6330;

    fn_454cc0(&g_00a702a0[v], 0x40);
}

void __fastcall t_4029b0(void)
{
    g_004c633c++;
}
