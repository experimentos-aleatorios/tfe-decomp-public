/*
 * probes/r_45ab50/READABLE.c -- Clean C reconstruction of 0x0045ab50 (571 B code / 576 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ab50..0x0045ad90 (TU 26, GAME).
 * - Semantics: Engine/video startup: initializes runtime flags, parses CLI args (-PC/-D3D/-AGP/-WIN),
 *   checks single-instance guard and 16-bit display mode (via MessageBoxA on error), initializes
 *   subsystems, allocates 32-slot World table (0x180 B) at g_004c6584, configures renderer vtable
 *   slot +0x104 on g_005ea754, and loads initial video mode and level/UI setup.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 576/576 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct VideoModeOut {
    short modeIndex;
    short modeCount;
    short width;
    short height;
} VideoModeOut;

typedef struct WorldSlot {
    int f0;
    int f4;
    void *tile;
} WorldSlot;

typedef struct World {
    WorldSlot slots[32];
} World;

typedef struct VObj {
    unsigned char pad[0x104];
    void (__fastcall *fn104)(int a1, int a2, int a3);
} VObj;

extern int g_004b60cc;
extern const char g_004b60d8[];
extern const char g_004b60e4[];
extern const char g_004b6118[];
extern const char g_004b6134[];
extern const char g_004b616c[];
extern const char g_004b6180[];
extern const char g_004b6188[];
extern const char g_004b6194[];
extern const char g_004b619c[];
extern const char g_004b61a4[];
extern const char g_004b61ac[];
extern World *g_004c6584;
extern int g_00546ac8;
extern int g_00546ad0;
extern int g_00546adc;
extern int g_00546ae4;
extern int g_00546ae8;
extern int g_00546aec;
extern int g_00546af0;
extern int g_005ea744;
extern int g_005ea748;
extern VObj *g_005ea754;
extern int g_00a8613c;
extern void *g_00a86144;
extern unsigned char g_00a86160[];
extern int g_00a866c8;
extern int g_00a866d4;
extern int g_00a86700;

extern int (__stdcall *g_004aa24c)(void *hWnd, const char *lpText, const char *lpCaption, unsigned int uType);

extern int __fastcall fn_4069a0(void);
extern void __fastcall fn_451700(void);
extern void __fastcall fn_457de0(void);
extern void __fastcall fn_4582d0(void);
extern void __fastcall fn_459920(void);
extern int __fastcall fn_459b70(VideoModeOut *out);
extern int __fastcall fn_459f60(void);
extern int __fastcall fn_459fc0(const char *src);
extern int __fastcall fn_45a480(void);
extern int __fastcall fn_45a6d0(void);
extern void __fastcall fn_45a7c0(void);
extern void __fastcall fn_45ad90(void);
extern void __fastcall fn_45ae00(void);
extern void __fastcall fn_45ae20(void);
extern void __fastcall fn_45ae30(void);
extern void __fastcall fn_45c320(int a, int b);
extern int __fastcall fn_45c3a0(void);
extern void __fastcall fn_45c480(void *this_ptr);
extern int __fastcall fn_45c950(void *self, int width, int height, int bpp, int mode);
extern int __fastcall fn_45cad0(void *obj, void *arg);
extern int __fastcall fn_45d620(const char *text);
extern void __fastcall fn_45f3e0(void);
extern void __fastcall fn_46b280(void);
extern int __fastcall fn_46c120(void);
extern void __fastcall fn_46c6e0(int value);
extern void __fastcall fn_46c700(void);
extern void __fastcall fn_46cd10(void);
extern int __fastcall fn_46f490(const char *src);
extern int __fastcall fn_46f9b0(void);
extern void *__cdecl fn_49d100(unsigned int size);
extern int __cdecl fn_49e460(const char *a, const char *b);

int __fastcall t_45ab50(int argc, char **argv)
{
    VideoModeOut vm;
    World *w;
    int i;

    fn_46c120();
    g_00546aec = 0;
    g_004b60cc = 1;
    g_00546ac8 = (g_00a866c8 != 0);

    for (; argc > 0; argc--, argv++) {
        if (fn_49e460(*argv, g_004b61ac) == 0) {
            g_00546aec = 1;
        }
        if (fn_49e460(*argv, g_004b61a4) == 0) {
            g_00546af0 = 1;
        }
        if (fn_49e460(*argv, g_004b619c) == 0) {
            g_00546ae8 = 1;
        }
        if (fn_49e460(*argv, g_004b6194) == 0) {
            g_00546ac8 = 1;
        }
    }

    fn_45d620(g_004b6188);
    if (fn_46f9b0() > 1) {
        fn_46b280();
        fn_45c480((void *)-1);
    }
    fn_45c320(0, 1);
    fn_46f490(g_004b6180);
    g_00a86144 = (void *)fn_45ae20;
    if (g_00a866d4 == 0) {
        g_00546adc = 1;
    }

    if (g_00546ac8 != 0) {
        if (g_00a8613c != 0x10) {
            g_004aa24c(0, g_004b6134, g_004b616c, 0);
            fn_45c3a0();
            fn_45c480((void *)-1);
        } else {
            fn_45c950(g_00a86160, 0x280, 0x1e0, 0x10, 0x101);
        }
    } else {
        fn_45cad0(g_00a86160, (void *)fn_45ae00);
        if (g_00546ad0 != 0) {
            fn_45c950(g_00a86160, 0x280, 0x1e0, 0x10, 1);
        } else {
            g_004aa24c(0, g_004b60e4, g_004b6118, 0);
            fn_45c3a0();
            fn_45c480((void *)-1);
        }
    }

    fn_45a6d0();
    g_00a86700 = 1;
    fn_45ad90();
    fn_459f60();
    fn_459fc0(g_004b60d8);
    if (g_00546ae4 != 0) {
        fn_45a480();
        fn_45a7c0();
    }
    if (!fn_4069a0()) {
        fn_45c3a0();
        return 0;
    }

    fn_4582d0();
    fn_46c700();
    fn_46cd10();
    fn_45f3e0();

    w = (World *)fn_49d100(0x180);
    if (w != 0) {
        for (i = 0; i < 0x20; i++) {
            w->slots[i].f0 = 0;
            w->slots[i].f4 = 0;
            w->slots[i].tile = 0;
        }
    } else {
        w = 0;
    }
    g_004c6584 = w;

    fn_46c6e0(1);
    fn_457de0();
    g_005ea754->fn104(g_005ea744, g_005ea748, 0x10);
    fn_459920();
    fn_459b70(&vm);
    fn_451700();
    fn_45ae30();
    return 0;
}
