/*
 * probes/r_435d20/cand.c
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00435d20..0x00435da8 (TU 18, GAME).
 * - Sets up globals, conditionally copies g_004c6554, calls fn_43b0b0/fn_440a90 on two panels.
 */

typedef struct PanelA {
    unsigned char pad0[0x16];
    unsigned char f16;
    unsigned char f17;
    unsigned char f18;
    unsigned char pad19[0x43];
} PanelA;

typedef struct Obj43B0B0 {
    unsigned char pad0[0x2184];
    void *buf1;
    void *buf2;
} Obj43B0B0;

typedef struct Ctx440a90 {
    unsigned char pad0[0x2184];
    void *p28;
    void *p34;
} Ctx440a90;

extern unsigned int *g_004b5c58;
extern int g_004c63dc;
extern unsigned int g_004c63e4;
extern unsigned int g_004c64b8;
extern int g_004c6544;
extern int g_004c6548;
extern int g_004c6554;
extern short g_00a371d4;
extern short g_00a371d6;
extern PanelA g_00a380c0;
extern PanelA g_00a4a058;

extern int __fastcall fn_43b0b0(Obj43B0B0 *self);
extern void __fastcall fn_440a90(Ctx440a90 *self);
extern int __fastcall fn_42d6c0(int a, int b);

int __fastcall t_435d20(short arg)
{
    g_004c64b8 = 0;
    g_004c63dc = 0;
    if (!(*g_004b5c58 & 0x08)) {
        g_004c63e4 = g_004c6554;
    }
    g_00a371d4 = arg;
    g_004c6548 = 0;
    g_004c6544 = 0;
    if (fn_43b0b0((Obj43B0B0 *)&g_00a380c0) || fn_43b0b0((Obj43B0B0 *)&g_00a4a058)) {
        return 1;
    }
    fn_440a90((Ctx440a90 *)&g_00a380c0);
    fn_440a90((Ctx440a90 *)&g_00a4a058);
    return (fn_42d6c0(g_00a371d4, g_00a371d6) != 0) ? 1 : 0;
}
