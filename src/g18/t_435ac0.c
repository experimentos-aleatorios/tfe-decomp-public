#include <stdio.h>
/* probe: verify late branch block in isolation */
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef struct GameObj { unsigned char p0[0x20]; u32 f20; unsigned char p24[0x1DC]; u32 f200; unsigned char p204[4]; u32 f208; unsigned char p20C[0x90]; u16 f29c; u16 f29e; unsigned char p2a0[0x52]; u8 f2F2; } GameObj;
typedef struct Slot32 { u32 f00; unsigned char p04[0x1C]; } Slot32;
typedef struct PanelA { unsigned char p0[0x59]; } PanelA;
typedef struct Obj44 { unsigned char p0[0x44]; u16 f44; } Obj44;
typedef struct Buf { int a,b; short w,h; int pad; } Buf;
extern u16 g_00a2da54,g_00a2da56,g_00a2da5c,g_00a2da5e; extern u32 g_00a2fac0; extern Slot32 g_00a30c00[]; extern u8 g_00a3662f; extern PanelA g_00a380c0,g_00a4a058; extern short g_00a5c660[]; extern u16 g_00a5c662,g_00a5c67a; extern short g_004b39b8[]; extern u32 *g_004b5c58; extern u32 g_004c63c4,g_004c63c8; extern u8 g_00a69288;
extern void __fastcall fn_442060(void); extern void __fastcall fn_445d40(void*); extern void __fastcall fn_442380(void*); extern void __fastcall fn_418e00(void); extern void __fastcall fn_414ab0(void); extern void __fastcall fn_44f6c0(short*); extern void __fastcall fn_44f7b0(void*); extern void __fastcall fn_4585b0(short*);
extern void __fastcall fn_44f740(short,short,short,short,short,short);
extern int __fastcall fn_4412f0(int,int,int,void*);
extern void __fastcall fn_409ca0(GameObj*,int); extern int __fastcall fn_41ae90(int,int); extern void __fastcall fn_410ff0(GameObj*,int); extern void __fastcall fn_41ac40(GameObj*,void*); extern void __fastcall fn_44fdf0(void*);
int __fastcall t_435ac0(void) {
    Buf result; GameObj *e; short neg;
    fn_442060(); fn_445d40(&g_00a380c0); fn_445d40(&g_00a4a058); fn_442380(&g_00a380c0); fn_442380(&g_00a4a058); fn_418e00(); fn_414ab0(); fn_44f6c0(g_00a5c660); fn_44f7b0(g_00a5c660); fn_4585b0(g_004b39b8);
    neg = (short)-g_00a2da54; fn_44f740(0x88,0,0,(short)g_00a2da56,500,neg);
    if (fn_4412f0(0,g_00a2da56,g_00a2da54,&result)) { g_00a5c662=(u16)result.w; g_00a5c67a=(u16)result.w; }
    e = (GameObj*)g_00a2fac0;
    if (e) {
        e->f20 = g_00a30c00[e->f2F2].f00;
        g_004c63c8=0; g_004c63c4=0; g_00a69288=0;
        if (*g_004b5c58 & 0x40000) fn_409ca0(e,0);
        else { int rot; fn_409ca0(e,0); rot=fn_41ae90(g_00a2da56-g_00a2da5c,g_00a2da54-g_00a2da5e); ((Obj44*)e->f20)->f44=(u16)(rot<<4); }
        e->f200=(u32)((int)g_00a2da56<<8); e->f208=(u32)((int)g_00a2da54<<8); e->f29c=(u16)((int)e->f200>>8); e->f29e=(u16)((int)e->f208>>8);
        fn_410ff0(e,g_00a3662f); fn_41ac40(e,g_00a5c660);
    }
    fn_44fdf0(g_00a5c660); return 0;
}
