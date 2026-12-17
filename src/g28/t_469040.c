/*
 * probes/r_469040/cand.c -- reconstruction of 0x00469040 (+ TU neighbours)
 *
 * PORT NOTES:
 * * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 * - 3-function packed span: t_469040, t_469110, t_469170
 * - /O2 implies /Gy which splits functions into separate COMDAT sections.
 */

typedef struct VideoObj {
    int field_000;
} VideoObj;

typedef struct WaitFlag {
    unsigned char ready;
} WaitFlag;

extern VideoObj g_00a86160;
extern WaitFlag *volatile g_007bcee8;
extern int g_00546ac8;
extern int g_007bce58;
extern int g_004b5c68;
extern int g_004b5c6c;
extern int g_004b5c70;
extern int g_004b5c74;
extern int g_004b5c78;
extern int g_004b5c7c;
extern int g_004b5c88;
extern int g_006aebe4;
extern int g_006aebe8;
extern int g_006aebec;
extern int g_006aebf4;
extern int g_006aebfc;
extern const char g_004b7d8c[];
extern const char g_004b7da4[];
extern int (__stdcall *g_004aa1c8)(int bShow);

extern void __fastcall fn_46c6b0(void);
extern int __fastcall fn_45c950(VideoObj *surf, int w, int h, int bpp, int flags);
extern int __fastcall fn_45d6d0(VideoObj *surf, int w, int h, int bpp, int mode);
extern int __cdecl fn_45b2b0(int a1, const char *a2);
extern int __fastcall fn_47b920(void);
extern void __fastcall fn_469680(void);
extern void __fastcall fn_4699f0(void);
extern void __fastcall fn_469a40(void);
extern void __cdecl fn_47b4c0(void *p);
extern void __cdecl fn_47b480(void *p);
extern void __fastcall fn_47ba60(void);
extern void __fastcall fn_4794d0(void);
extern int __fastcall fn_477a50(void);
extern void __fastcall fn_45ffa0(void);

int __fastcall t_469040(int width, int height, int bpp)
{
    fn_46c6b0();

    g_004b5c70 = width - 1;
    g_004b5c68 = width;
    g_004b5c6c = height;
    g_004b5c78 = width;
    g_004b5c7c = height;
    g_004b5c74 = height - 1;
    g_004b5c88 = bpp;

    if (g_00546ac8)
        fn_45c950(&g_00a86160, width, height, bpp, 0x101);
    else
        fn_45c950(&g_00a86160, width, height, bpp, 1);

    if (g_00546ac8) {
        g_006aebe8 = fn_45d6d0(&g_00a86160, width, height, bpp, 5);
        if (g_006aebe8 == 0)
            fn_45b2b0(0, g_004b7da4);
    } else {
        g_006aebe8 = g_00a86160.field_000;
    }

    if (fn_47b920() == 0)
        fn_45b2b0(0, g_004b7d8c);

    g_004aa1c8(1);
    return 1;
}

int __fastcall t_469110(void)
{
    fn_469680();

    if (g_006aebe4) {
        while (!(g_007bcee8->ready & 1)) {
        }
    }

    if (g_00546ac8 == 0)
        fn_47ba60();

    fn_46c6b0();
    g_006aebf4 = 0;
    fn_45ffa0();
    fn_47b4c0(&g_007bce58);
    g_006aebec = 1;
    return 0;
}

int __fastcall t_469170(void)
{
    fn_4699f0();
    fn_469a40();
    g_006aebec = 0;
    fn_47b480(&g_007bce58);

    if (g_00546ac8) {
        fn_47ba60();
        fn_4794d0();
    }

    fn_477a50();
    g_006aebfc++;
    return 0;
}
