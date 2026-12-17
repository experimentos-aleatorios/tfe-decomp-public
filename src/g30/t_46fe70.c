/*
 * probes/r_46fe70/cand.c
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046fe70..0x0047011f (683 B code / 688 B span, TU 30).
 * - 4-function packed span: t_46fe70, t_46fe90, t_4700d0, t_470100.
 * - EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */

typedef struct Obj45d840 {
    unsigned char pad0[0x0c];
    void *field_0c;
    unsigned int field_10;
} Obj45d840;

typedef struct Obj4728e0 {
    char pad0[4];
    void *dd;
    char pad8[0x20];
    int hwnd;
} Obj4728e0;

typedef struct Mode46FE90 {
    int w;
    int h;
    int sel;
} Mode46FE90;

extern int g_004b5c68;
extern int g_004b5c6c;
extern int g_004b5c70;
extern int g_004b5c74;
extern int g_004b5c78;
extern int g_004b5c7c;
extern int g_004b5c88;
extern int g_004b8bb0;
extern void *g_004b8bb4;
extern Mode46FE90 g_004b8bc8[1];
extern const char g_004b8c9c[];
extern int g_00510584;
extern int g_00546ac8;
extern int g_00546ad4;
extern int g_007a0698;
extern int g_007a083c;
extern int g_007a0840;
extern void *g_007a0844;
extern int g_007a084c;
extern int g_007a0854;
extern void *g_00a86130;
extern Obj45d840 *g_00a86160;
extern int g_00a866c8;
extern Obj4728e0 *g_00a866d8;

extern int __cdecl fn_45b2b0(int a1, const char *a2, ...);
extern void __fastcall fn_45d500(int value);
extern void __fastcall fn_45d840(Obj45d840 *obj);
extern void __fastcall fn_45ffa0(void);
extern void __fastcall fn_46fc60(void);
extern void __fastcall fn_46fce0(void);
extern void *__fastcall fn_46fb90(int idx);
extern void __fastcall fn_46fdb0(void);
extern int __fastcall fn_4728e0(Obj4728e0 *self, int flags);
extern int __fastcall fn_478e10(void);
extern int __stdcall fn_47e0b0(void *a, int b, int c);
extern void __stdcall fn_47e0d0(void);
extern void __stdcall fn_47e0f0(void);
extern int __stdcall fn_47e190(void *a, int b, int c, int d, int e, int f, int g);
extern void __stdcall fn_47e1d0(int a);
extern int __stdcall fn_47e210(int *buf);
extern void __stdcall fn_47e230(int a);
extern void __stdcall fn_47e250(int a, int b, int c);
extern void __stdcall fn_47e270(int a, int b, int c);
extern void __stdcall fn_47e290(int a, int b);
extern void __stdcall fn_47e2b0(int a);
extern void __stdcall fn_47e2d0(int a);
extern void __stdcall fn_47e2f0(int a);
extern void __stdcall fn_47e310(int a);
extern void __stdcall fn_47e330(int a);
extern int __stdcall fn_47e470(void);
extern void __fastcall fn_47ed30(void);
extern void __fastcall fn_47ee90(void);

void __fastcall t_46fe70(int mode)
{
    if (g_00a866c8 == 0) {
        if (mode == 0) {
            fn_46fc60();
        } else {
            fn_46fce0();
        }
    }
}

int __fastcall t_46fe90(int w, int h, int c)
{
    int i;
    int param;
    void *r;
    int buf[37];

    g_004b5c70 = w - 1;
    g_004b5c74 = h - 1;
    g_004b5c88 = c;
    g_004b5c68 = w;
    g_004b5c6c = h;
    g_004b5c78 = w;
    g_004b5c7c = h;
    g_00510584 = 0;

    for (i = 0; i < 1; i++) {
        if (g_004b8bc8[i].w == w && g_004b8bc8[i].h == h)
            goto found;
    }
    return 0;

found:

    if (g_007a0840 == 0 && fn_47e470() != 0)
        return 0;

    g_007a0840 = 1;
    fn_47e0d0();

    if (fn_47e210(buf) == 0) {
        fn_47e0f0();
        return 0;
    }

    switch (buf[1]) {
    case 0:
        g_007a0854 = 2;
        break;
    case 1:
    case 2:
        g_007a0854 = 1;
        break;
    }

    g_004b8bb0 = buf[4];
    fn_45d840(g_00a86160);
    g_00a86160 = 0;
    fn_4728e0(g_00a866d8, 8);
    g_004b8bb0 = 1;

    fn_47e230(0);

    param = g_004b8bc8[i].sel;
    if (g_00546ac8 != 0) {
        param = 0xff;
    }
    g_007a0698 = param;
    if (fn_47e190(g_00a86130, param, 0, 0, 0, 2, 1) == 0) {
        if (g_00a866c8 == 0)
            return 0;
        if (fn_47e190(g_00a86130, g_004b8bc8[i].sel, 0, 0, 0, 2, 1) == 0)
            return 0;
        g_007a0698 = g_004b8bc8[i].sel;
    }

    r = fn_46fb90(0);
    g_007a0844 = r;
    if (r == 0) {
        fn_45b2b0(0, g_004b8c9c);
        return 0;
    }

    fn_47e330(0);
    fn_47e310(7);
    fn_47e2f0(0);
    fn_47e2d0(6);
    fn_47e2b0(3);
    fn_47e290(0, 1);
    fn_47e270(0, 0, 0);
    fn_47e250(0, 1, 1);
    if (g_00546ad4 != 0) {
        fn_46fdb0();
        fn_47e1d0(2);
    } else {
        fn_47e1d0(0);
    }
    fn_45d500((int)t_46fe70);
    g_007a083c = 1;
    return 1;
}

int __fastcall t_4700d0(void)
{
    fn_46fdb0();
    fn_47ed30();
    fn_47e0b0(g_004b8bb4, 1, 0xffff);
    fn_45ffa0();
    return 1;
}

int __fastcall t_470100(void)
{
    g_007a084c++;
    fn_47ee90();
    fn_47ed30();
    fn_478e10();
    return 1;
}
