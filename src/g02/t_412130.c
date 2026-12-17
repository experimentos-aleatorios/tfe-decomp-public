/*
 * src/g02/t_412130.c -- Clean C reconstruction of 0x00412130 (208 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00412130..0x00412200 (TU 2, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

/*
 * probes/r_412130/cand.c
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u16 g_00a69014[];
extern u16 g_00a6905a[];
extern u16 g_00a690a0[];
extern u16 g_00a690e6[];

typedef struct SoundGlobals {
    u32 flags;
    u8  pad4[2];
    u8  byte6;
    u8  pad7[0x11];
    u16 words18[1];
} SoundGlobals;

extern SoundGlobals *g_004b5c58;

void __fastcall t_412130(u8 type, u16 param_dx, u8 a4, u8 a5)
{
    u8 t = type;
    u32 idx = (u32)t;
    u16 *p;

    p = &g_00a6905a[idx];
    *p = (u16)a4;

    p = &g_00a69014[idx];
    *p = (u16)a5;

    p = &g_00a690a0[idx];
    *p = param_dx;

    g_00a690e6[idx] = 0x100;

    if (t >= 2 && t <= 5) {
        g_00a690e6[idx] = 0x200;
    }

    if (t == 0x1b || t == 0x08 || t == 0x07 || t == 0x0c ||
        t == 0x0d || t == 0x0e || t == 0x0f || t == 0x0a ||
        t == 0x09 || t == 0x0b || t == 0x11 || t == 0x12 ||
        t == 0x13 || t == 0x14 || t == 0x10) {
        g_00a690e6[idx] <<= 1;
    }

    if (g_004b5c58->flags & 0x01000000) {
        g_004b5c58->words18[idx] = 1;
        g_004b5c58->byte6 = 1;
    }
}
