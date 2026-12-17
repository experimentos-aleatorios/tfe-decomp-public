/*
 * PORT NOTES:
 * t_470540 - initializes renderer descriptor/vtable block at 0x7a06e0.
 * Copies "3DFX" string to 0x7a06e4 (via strlen+memcpy pattern), sets type=4,
 * then fills function pointer table at 0x7a07c8..0x7a0834 with constants
 * and function addresses. Returns void-like (no meaningful ret value used,
 * but compiled as ret). __fastcall with ecx live-in (unused).
 */
#include <string.h>
#pragma intrinsic(memcpy, strcpy)

typedef void (*FnVoid)(void);

typedef struct RendererDesc470540 {
    int type;               /* +0x00 0x7a06e0 */
    char name[0xE4];        /* +0x04 0x7a06e4 */
    int field_E8;           /* +0xE8 0x7a07c8 */
    int field_EC;           /* +0xEC 0x7a07cc */
    int field_F0;           /* +0xF0 0x7a07d0 */
    int field_F4;           /* +0xF4 0x7a07d4 */
    FnVoid fn_F8;           /* +0xF8 0x7a07d8 */
    FnVoid fn_FC;           /* +0xFC 0x7a07dc */
    FnVoid fn_100;          /* +0x100 0x7a07e0 */
    FnVoid fn_104;          /* +0x104 0x7a07e4 */
    FnVoid fn_108;          /* +0x108 0x7a07e8 */
    FnVoid fn_10C;          /* +0x10C 0x7a07ec */
    FnVoid fn_110;          /* +0x110 0x7a07f0 */
    FnVoid fn_114;          /* +0x114 0x7a07f4 */
    FnVoid fn_118;          /* +0x118 0x7a07f8 */
    FnVoid fn_11C;          /* +0x11C 0x7a07fc */
    FnVoid fn_120;          /* +0x120 0x7a0800 */
    FnVoid fn_124;          /* +0x124 0x7a0804 */
    FnVoid fn_128;          /* +0x128 0x7a0808 */
    int field_12C;          /* +0x12C 0x7a080c - not set? */
    FnVoid fn_130;          /* +0x130 0x7a0810 */
    FnVoid fn_134;          /* +0x134 0x7a0814 */
    FnVoid fn_138;          /* +0x138 0x7a0818 */
    FnVoid fn_13C;          /* +0x13C 0x7a081c */
    FnVoid fn_140;          /* +0x140 0x7a0820 */
    FnVoid fn_144;          /* +0x144 0x7a0824 */
    FnVoid fn_148;          /* +0x148 0x7a0828 */
    FnVoid fn_14C;          /* +0x14C 0x7a082c */
    FnVoid fn_150;          /* +0x150 0x7a0830 */
    FnVoid fn_154;          /* +0x154 0x7a0834 */
} RendererDesc470540;

extern RendererDesc470540 g_007a06e0;
extern const char g_004b8cd8[];

extern void fn_46fb10(void);
extern void fn_470160(void);
extern void fn_46fe90(void);
extern void fn_470120(void);
extern void fn_4700d0(void);
extern void fn_470100(void);
extern void fn_4701b0(void);
extern void fn_4701f0(void);
extern void fn_470530(void);
extern void fn_4701d0(void);
extern void fn_4702f0(void);
extern void fn_470340(void);
extern void fn_46fb60(void);
extern void fn_460220(void);
extern void fn_478010(void);
extern void fn_480190(void);
extern void fn_47eec0(void);
extern void fn_47fbb0(void);
extern void fn_47f1d0(void);
extern void fn_47f580(void);
extern void fn_4802f0(void);
extern void fn_468e20(void);
extern void fn_469580(void);

void __fastcall t_470540(void)
{
    g_007a06e0.type = 4;
    strcpy(g_007a06e0.name, g_004b8cd8);

    g_007a06e0.field_EC = 1;
    g_007a06e0.field_E8 = 0;
    g_007a06e0.field_F0 = 0;
    g_007a06e0.field_F4 = 1;
    g_007a06e0.fn_F8 = fn_46fb10;
    g_007a06e0.fn_100 = fn_470160;
    g_007a06e0.fn_104 = fn_46fe90;
    g_007a06e0.fn_108 = fn_470120;
    g_007a06e0.fn_10C = fn_4700d0;
    g_007a06e0.fn_110 = fn_470100;
    g_007a06e0.fn_114 = fn_4701b0;
    g_007a06e0.fn_118 = fn_4701f0;
    g_007a06e0.fn_11C = fn_470530;
    g_007a06e0.fn_120 = fn_4701d0;
    g_007a06e0.fn_124 = fn_4702f0;
    g_007a06e0.fn_128 = fn_470340;
    g_007a06e0.fn_FC = fn_46fb60;
    g_007a06e0.fn_130 = fn_460220;
    g_007a06e0.fn_134 = fn_478010;
    g_007a06e0.fn_138 = fn_480190;
    g_007a06e0.fn_13C = fn_47eec0;
    g_007a06e0.fn_140 = fn_47fbb0;
    g_007a06e0.fn_144 = fn_47f1d0;
    g_007a06e0.fn_148 = fn_47f580;
    g_007a06e0.fn_14C = fn_4802f0;
    g_007a06e0.fn_150 = fn_468e20;
    g_007a06e0.fn_154 = fn_469580;
}
