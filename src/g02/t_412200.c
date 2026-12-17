/* PORT NOTES:
 * - Target: PC.EXE VA 0x00412200..0x004124c8 (713 B code / 720 B span).
 * - Semantics: Initializes controller/settings state: clears flags, selects base
 *   values from globals, registers key/button bindings via fn_412130, sets defaults.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - BREAKTHROUGH: g_00a68fc4 must be `unsigned short` (not u8) for direct
 *   `and BYTE PTR [global], imm8` encoding via 80 25.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern short g_00a68fc4;
extern u16 g_00a68fce;
extern u16 g_00a68fd0;
extern u8  g_00a68fd5;
extern u8  g_00a68fd4;
extern u8  g_00a68fd6;
extern u32 g_00a6900c;
extern u32 g_00a69000;
extern u32 g_00a69010;
extern u16 g_00a365d8;
extern short g_00a371d6;
extern u16 g_00a68fc2;
extern u16 g_00a6912e;
extern u16 g_00a68fc0;
extern u16 g_00a68fc8;
extern u16 g_00a68fca;
extern u16 g_00a69130;
extern u16 g_00a69132;
extern u16 g_00a69136;
extern u16 g_00a69138;
extern u16 g_00a6913a;
extern u32 g_00a69148;
extern u32 g_00a69144;
extern u32 g_00a69140;
extern u16 g_00a6912c;
extern u16 g_00a69134;
extern u16 g_00a6913c;

extern u32 g_004c6538;
extern u16 g_004c6558;

extern void __fastcall fn_412130(u8 type, u16 param_dx, u8 a4, u8 a5);

void __fastcall t_412200(void)
{
    u32 base;

    g_00a68fc4 &= 0xffe7;
    base = g_004c6538;
    g_00a68fce = 0;
    g_00a68fd0 = 0;
    g_00a68fd5 = 0;
    g_00a68fd4 = 0;
    g_00a68fd6 = 0;

    if (g_004c6558 == 8) {
        g_00a6900c = 0;
    } else {
        g_00a6900c = base;
        if (base == 0)
            g_00a6900c = 1;
    }

    g_00a69000 = base;
    g_00a69010 = base - 0x7d0;

    g_00a365d8 = 0;
    fn_412130(0x01, 0x1ca, 0x40, 0x40);

    fn_412130(0x02, 0x1cc, 0, 0);
    fn_412130(0x03, 0x1cd, 0, 0);
    fn_412130(0x04, 0x1ce, 0, 0);
    fn_412130(0x05, 0x1cf, 0, 0);
    fn_412130(0x06, 0x1d0, 0, 0);
    fn_412130(0x07, 0x1d1, 0, 0);
    fn_412130(0x08, 0x1d2, 0, 0);
    fn_412130(0x09, 0x1d3, 0, 0);
    fn_412130(0x0a, 0x1d4, 0, 0);
    fn_412130(0x0b, 0x1d5, 0, 0);
    fn_412130(0x0c, 0x1d6, 0, 0);
    fn_412130(0x0d, 0x1d7, 0, 0);
    fn_412130(0x0e, 0x1d8, 0, 0);
    fn_412130(0x0f, 0x1d9, 0, 0);
    fn_412130(0x10, 0x1da, 0, 0);
    fn_412130(0x11, 0x1db, 0, 0);
    fn_412130(0x12, 0x1dc, 0, 0);
    fn_412130(0x13, 0x1dd, 0, 0);
    fn_412130(0x14, 0x1de, 0, 0);

    fn_412130(0x15, 0x1cb, 0x40, 0x40);
    fn_412130(0x16, 0x1df, 0x40, 0x40);
    fn_412130(0x17, 0x1e0, 0x40, 0x40);
    fn_412130(0x18, 0x1e1, 0x40, 0x40);

    fn_412130(0x19, 0x1e3, 0, 0);
    fn_412130(0x1a, 0x1e2, 0, 0);
    fn_412130(0x1b, 0x1e4, 0, 0);
    fn_412130(0x1c, 0x1e5, 0, 0);
    fn_412130(0x1d, 0x1e6, 0, 0);
    fn_412130(0x1e, 0x1e7, 0, 0);
    fn_412130(0x1f, 0x1e8, 0, 0);
    fn_412130(0x20, 0x1e9, 0, 0);
    fn_412130(0x21, 0x1ea, 0, 0);

    g_00a68fc2 = 0;
    g_00a6912e = 0;
    g_00a68fc0 = (g_00a371d6 < 2) ? 2 : 1;
    g_00a68fc4 &= 0xff9f;
    g_00a68fc8 = 0x3c;
    g_00a68fca = 0x3c;
    g_00a69130 = 0;
    g_00a69132 = 0;
    g_00a69136 = 0;
    g_00a69138 = 0;
    g_00a6913a = 0;
    g_00a69148 = 0;
    g_00a69144 = 0;
    g_00a69140 = 0;
    g_00a6912c = 0x1000;
    g_00a69134 = 0x1000;
    g_00a6913c = 0x1000;
}
