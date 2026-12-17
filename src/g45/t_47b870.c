/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047b870 (168 B code / 176 B span, TU 45, GAME).
 * - Multi-function packed span (2 functions): t_47b870, t_47b890.
 * - EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 under wibo 1.2.0.
 */

typedef struct WinObj {
    short field_00;
    char pad_02[0x0a];
    int field_0c;
    char pad_10[0x0c];
    unsigned char field_1c;
    char pad_1d[0x0f];
    int field_2c;
} WinObj;

typedef struct RendOut {
    int field_00;
    short field_04;
    unsigned char field_06;
} RendOut;

extern void *g_007bce54;
extern WinObj *g_006aebe8;
extern int g_006aebf0;
extern int g_00a866c8;
extern char g_004c01d4[];

__declspec(dllimport) int __stdcall FreeLibrary(void *hModule);

extern int __cdecl fn_45b2b0(int a1, const char *a2);
extern void __fastcall fn_45e770(WinObj *win);
extern void __fastcall fn_45e7e0(WinObj *win);
extern void __fastcall fn_4794d0(void);

int __cdecl t_47b870(void)
{
    if (g_007bce54 != 0) {
        FreeLibrary(g_007bce54);
    }
    g_007bce54 = 0;
    return 1;
}

int __cdecl t_47b890(RendOut *out)
{
    RendOut *r;
    WinObj *win;

    r = out;
    win = g_006aebe8;
    if (win != 0) {
        g_006aebf0 = 1;
        fn_45e770(win);

        r->field_00 = g_006aebe8->field_0c;
        r->field_04 = g_006aebe8->field_00;

        if (g_00a866c8 == 0) {
            fn_45e7e0(g_006aebe8);
            g_006aebf0 = 0;
            fn_4794d0();
        }

        win = g_006aebe8;
        if (win->field_2c == 4) {
            r->field_06 = 0x0f;
            return 0;
        }
        r->field_06 = win->field_1c;
        return 0;
    }

    fn_45b2b0(0x15, g_004c01d4);
    return 0;
}
