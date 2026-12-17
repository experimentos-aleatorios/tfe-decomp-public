#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * probes/r_45a250/cand.c
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a250 (GAME / TU 26, 502 B code / 512 B span).
 * - One address-taken Locals block: the two resolution words sit immediately
 *   below the 256-byte path buffer, exactly filling the 0x108-byte frame.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
typedef struct ResEntry { int width; int height; int field_008; } ResEntry;
typedef struct Gfx {
    int mode; unsigned char pad004[0x24]; ResEntry res[16]; int resCount;
    unsigned char pad0ec[0x18];
    void (__fastcall *setMode)(int a, int b, int c);
    void (__fastcall *reset)(void);
} Gfx;
typedef struct Locals {
    int a;
    int b;
    char path[256];
} Locals;
typedef struct VideoObj { char _dummy; } VideoObj;
typedef struct Obj45d8a0 { char _dummy; } Obj45d8a0;

extern int g_004b5c78, g_004b5c7c, g_00546ac8;
extern char g_00546948[];
extern Gfx *g_005ea754;
extern unsigned char g_00a86160[];
extern const char g_004ad070[], g_004b5fac[], g_004b5fb8[], g_004b5fbc[];
extern int __fastcall fn_46c120(void);
extern int __fastcall fn_45af10(void *arg);
extern int __fastcall fn_45c950(VideoObj *self, int width, int height, int bpp, int mode);
extern void __fastcall fn_45d8a0(Obj45d8a0 *self);
extern void __fastcall fn_4582d0(void);
extern int __fastcall fn_457ce0(void);
extern int __fastcall fn_457d50(void);
extern void __fastcall fn_46e4b0(int a, int b);
extern void __fastcall fn_46e610(void);
extern void __fastcall fn_46e640(void);
extern void __fastcall fn_46e5f0(void);
extern void __fastcall fn_46e870(int a, int b, int c);
extern int __fastcall fn_46e680(char *path, int a, int b, int c, int d);
extern void __fastcall fn_46d330(char *driver, char *path);

int __fastcall t_45a250(char *name)
{
    Locals l;
    int width;
    int height;
    char *ext;
    Gfx *gfx;
    int i;
    int k;

    fn_46c120();
    width = 0x280;
    height = 0x1e0;
    l.a = g_004b5c78;
    l.b = g_004b5c7c;
    sprintf(l.path, g_004ad070, g_00546948, name);
    if (fn_45af10(l.path) != 0 && (ext = strchr(name, '.')) != 0) {
    ext++;
    gfx = g_005ea754;
    i = gfx->resCount;
    if (i > 0) {
        for (k = 0; k < i; k++) {
            if (gfx->res[k].width == 0x140 && gfx->res[k].height == 0xf0) { width = 0x140; height = 0xf0; }
        }
    }
    if (g_005ea754->mode == 2 || g_005ea754->mode == 3) {
        g_005ea754->reset();
        if (g_00546ac8)
            fn_45c950((VideoObj *)g_00a86160, width, height, 0x10, 0x101);
        else
            fn_45c950((VideoObj *)g_00a86160, width, height, 0x10, 1);
    }
    if (g_005ea754->mode == 4) {
        g_005ea754->reset();
        if (g_00546ac8)
            fn_45c950((VideoObj *)g_00a86160, width, height, 0x10, 0x101);
        else
            fn_45c950((VideoObj *)g_00a86160, width, height, 0x10, 1);
    }
    if (_strcmpi(ext, g_004b5fbc) == 0) {
        fn_4582d0(); fn_46e4b0(0, 0); fn_46e870(0, 0, 0); fn_46e610();
        width = fn_46e680(l.path, 0, 0x1f4, 0x3f, 0);
        fn_46e640(); fn_46e5f0(); fn_4582d0();
    } else {
        width = l.a;
    }
    if (_strcmpi(ext, g_004b5fb8) == 0) {
        fn_457ce0(); fn_4582d0(); fn_46d330((char *)g_004b5fac, l.path); fn_4582d0(); fn_457d50();
    }
    fn_45d8a0(*(Obj45d8a0 **)g_00a86160);
    gfx = g_005ea754;
    if (g_005ea754->mode == 2 || g_005ea754->mode == 3) {
        g_005ea754->setMode(l.a, l.b, 0x10);
        gfx = g_005ea754;
    }
    if (g_005ea754->mode == 4) {
        g_005ea754->setMode(l.a, l.b, 0x10);
    }
        return width;
    }
    return 1;
}
