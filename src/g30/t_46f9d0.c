#include <string.h>

#pragma intrinsic(memcpy, strcpy)

/* PORT NOTES:
 * - Target: PC.EXE VA 0x0046f9d0..0x0046fb60 (397 B code / 400 B span, TU 30, 2-function packed span).
 * - EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 * - Semantics: t_46f9d0 initializes PowerVR gfx device descriptor at g_0069e288;
 *   t_46fb10 probes renderer, copies mode table, returns success.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 under wibo 1.2.0.
 */

typedef void (__fastcall *GfxFunc)(void);

typedef struct GfxDevice {
    int     enabled;    /* +0x000 0x69e288 */
    char    name[0xE4]; /* +0x004 0x69e28c */
    int     type;       /* +0x0e8 0x69e370 */
    int     flags04;    /* +0x0ec 0x69e374 */
    int     flags08;    /* +0x0f0 0x69e378 */
    int     flags0c;    /* +0x0f4 0x69e37c */
    GfxFunc fn10;       /* +0x0f8 0x69e380 */
    GfxFunc fn14;       /* +0x0fc 0x69e384 */
    GfxFunc fn18;       /* +0x100 0x69e388 */
    GfxFunc fn1c;       /* +0x104 0x69e38c */
    GfxFunc fn20;       /* +0x108 0x69e390 */
    GfxFunc fn24;       /* +0x10c 0x69e394 */
    GfxFunc fn28;       /* +0x110 0x69e398 */
    GfxFunc fn2c;       /* +0x114 0x69e39c */
    GfxFunc fn30;       /* +0x118 0x69e3a0 */
    GfxFunc fn34;       /* +0x11c 0x69e3a4 */
    GfxFunc fn38;       /* +0x120 0x69e3a8 */
    GfxFunc fn3c;       /* +0x124 0x69e3ac */
    GfxFunc fn40;       /* +0x128 0x69e3b0 */
    GfxFunc fn44;       /* +0x12c 0x69e3b4 */
    GfxFunc fn48;       /* +0x130 0x69e3b8 */
    int     field4c;    /* +0x134 0x69e3bc */
    GfxFunc fn50;       /* +0x138 0x69e3c0 */
    GfxFunc fn54;       /* +0x13c 0x69e3c4 */
    GfxFunc fn58;       /* +0x140 0x69e3c8 */
    GfxFunc fn5c;       /* +0x144 0x69e3cc */
    GfxFunc fn60;       /* +0x148 0x69e3d0 */
    GfxFunc fn64;       /* +0x14c 0x69e3d4 */
    GfxFunc fn68;       /* +0x150 0x69e3d8 */
    GfxFunc fn6c;       /* +0x154 0x69e3dc */
} GfxDevice;

typedef struct Mode46FE90 {
    int w;
    int h;
    int sel;
} Mode46FE90;

typedef struct RendererDesc470540 {
    int type;               /* +0x00 0x7a06e0 */
    char name[0xE4];        /* +0x04 0x7a06e4 */
    int field_E8;           /* +0xE8 0x7a07c8 */
    int field_EC;           /* +0xEC 0x7a07cc */
    int field_F0;           /* +0xF0 0x7a07d0 */
    int field_F4;           /* +0xF4 0x7a07d4 */
} RendererDesc470540;

extern const char g_004b8ba8[];
extern GfxDevice g_0069e288;

extern void __fastcall fn_458340(void);
extern void __fastcall fn_468f40(void);
extern void __fastcall fn_469010(void);
extern void __fastcall fn_469040(void);
extern void __fastcall fn_469110(void);
extern void __fastcall fn_469170(void);
extern void __fastcall fn_4691c0(void);
extern void __fastcall fn_4691e0(void);
extern void __fastcall fn_469270(void);
extern void __fastcall fn_469370(void);
extern void __fastcall fn_469480(void);
extern void __fastcall fn_469520(void);
extern void __fastcall fn_469580(void);
extern void __fastcall fn_469590(void);
extern void __fastcall fn_4695e0(void);
extern void __fastcall fn_469af0(void);
extern void __fastcall fn_469cd0(void);
extern void __fastcall fn_469f20(void);
extern void __fastcall fn_46a470(void);
extern void __fastcall fn_46a940(void);
extern void __fastcall fn_46aa50(void);
extern void __fastcall fn_46aee0(void);
extern void __fastcall fn_47bcb0(void);

extern int __cdecl fn_47e470(void);
extern int __fastcall fn_47ea70(void);

extern Mode46FE90 g_004b8bc8[];
extern Mode46FE90 g_007a0708[];
extern int g_007a07c8;

void __fastcall t_46f9d0(void)
{
    g_0069e288.enabled = 3;
    strcpy(g_0069e288.name, g_004b8ba8);

    g_0069e288.flags08 = 0;
    g_0069e288.flags0c = 1;
    g_0069e288.type = 0;
    g_0069e288.flags04 = 1;
    g_0069e288.fn10 = fn_468f40;
    g_0069e288.fn18 = fn_4691c0;
    g_0069e288.fn1c = fn_469040;
    g_0069e288.fn20 = fn_4691e0;
    g_0069e288.fn24 = fn_469110;
    g_0069e288.fn28 = fn_469170;
    g_0069e288.fn2c = fn_469270;
    g_0069e288.fn30 = fn_469370;
    g_0069e288.fn34 = fn_469520;
    g_0069e288.fn38 = fn_458340;
    g_0069e288.fn3c = fn_469480;
    g_0069e288.fn40 = fn_469590;
    g_0069e288.fn44 = fn_4695e0;
    g_0069e288.fn14 = fn_469010;
    g_0069e288.fn48 = fn_47bcb0;
    g_0069e288.field4c = 0;
    g_0069e288.fn50 = fn_46a940;
    g_0069e288.fn54 = fn_469af0;
    g_0069e288.fn58 = fn_46a470;
    g_0069e288.fn5c = fn_469cd0;
    g_0069e288.fn60 = fn_469f20;
    g_0069e288.fn64 = fn_46aa50;
    g_0069e288.fn68 = fn_46aee0;
    g_0069e288.fn6c = fn_469580;
}

int __fastcall t_46fb10(void)
{
    int i;
    if (!fn_47e470())
        return 0;

    g_007a07c8 = 1;
    for (i = 0; i < 1; i++) {
        g_007a0708[i].w = g_004b8bc8[i].w;
        g_007a0708[i].h = g_004b8bc8[i].h;
        g_007a0708[i].sel = 16;
    }

    return fn_47ea70() != 0;
}
