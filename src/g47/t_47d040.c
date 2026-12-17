/*
 * src/g47/t_47d040.c -- Clean C reconstruction of DirectInput c_dfDIJoystick2
 *                       (PC.EXE VA 0x0047d040..0x0047daa0, TU 47, 2656 B span / 2648 B data).
 *
 * PORT NOTES:
 * - DirectInput 5.0's `dinput.lib` emits `c_dfDIJoystick2` directly into `.text`
 *   via `#pragma data_seg(".text")`: 164 `DIOBJECTDATAFORMAT` entries (`t_47d040`,
 *   0x0047d040..0x0047da80) followed by the 24-byte `DIDATAFORMAT` descriptor
 *   (`g_0047da80`, 0x0047da80..0x0047da98, referenced by `src/g28/t_46c800.c`).
 * - GUIDs in `.rdata`:
 *     g_004aac98 = GUID_XAxis,  g_004aac88 = GUID_YAxis,  g_004aac78 = GUID_ZAxis,
 *     g_004aac68 = GUID_RxAxis, g_004aac58 = GUID_RyAxis, g_004aac48 = GUID_RzAxis,
 *     g_004aac38 = GUID_Slider, g_004aac28 = GUID_POV.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#pragma data_seg(".text")

#include <stddef.h>

extern unsigned char g_004aac98; /* GUID_XAxis  */
extern unsigned char g_004aac88; /* GUID_YAxis  */
extern unsigned char g_004aac78; /* GUID_ZAxis  */
extern unsigned char g_004aac68; /* GUID_RxAxis */
extern unsigned char g_004aac58; /* GUID_RyAxis */
extern unsigned char g_004aac48; /* GUID_RzAxis */
extern unsigned char g_004aac38; /* GUID_Slider */
extern unsigned char g_004aac28; /* GUID_POV    */

typedef struct DIOBJECTDATAFORMAT_T {
    const void   *pguid;
    unsigned long dwOfs;
    unsigned long dwType;
    unsigned long dwFlags;
} DIOBJECTDATAFORMAT_T; /* sizeof == 0x10 */

typedef struct DIDATAFORMAT_T {
    unsigned long dwSize;
    unsigned long dwObjSize;
    unsigned long dwFlags;
    unsigned long dwDataSize;
    unsigned long dwNumObjs;
    const DIOBJECTDATAFORMAT_T *rgodf;
} DIDATAFORMAT_T; /* sizeof == 0x18 */

/* DirectInput object type masks & aspect flags */
#define DI_AXIS_OPT   0x80ffff03ul /* DIDFT_OPTIONAL | DIDFT_ANYINSTANCE | DIDFT_AXIS   */
#define DI_POV_OPT    0x80ffff10ul /* DIDFT_OPTIONAL | DIDFT_ANYINSTANCE | DIDFT_POV    */
#define DI_BTN_OPT    0x80ffff0cul /* DIDFT_OPTIONAL | DIDFT_ANYINSTANCE | DIDFT_BUTTON */

#define AXIS_BLOCK(base_ofs, slider_ofs, aspect) \
    { &g_004aac98, (base_ofs) + 0x00ul, DI_AXIS_OPT, (aspect) }, \
    { &g_004aac88, (base_ofs) + 0x04ul, DI_AXIS_OPT, (aspect) }, \
    { &g_004aac78, (base_ofs) + 0x08ul, DI_AXIS_OPT, (aspect) }, \
    { &g_004aac68, (base_ofs) + 0x0cul, DI_AXIS_OPT, (aspect) }, \
    { &g_004aac58, (base_ofs) + 0x10ul, DI_AXIS_OPT, (aspect) }, \
    { &g_004aac48, (base_ofs) + 0x14ul, DI_AXIS_OPT, (aspect) }, \
    { &g_004aac38, (slider_ofs) + 0x00ul, DI_AXIS_OPT, (aspect) }, \
    { &g_004aac38, (slider_ofs) + 0x04ul, DI_AXIS_OPT, (aspect) }

#define BTN_OBJ(ofs) { NULL, (unsigned long)(ofs), DI_BTN_OPT, 0ul }
#define BTN_ROW(base) \
    BTN_OBJ((base) + 0), BTN_OBJ((base) + 1), BTN_OBJ((base) + 2), BTN_OBJ((base) + 3), \
    BTN_OBJ((base) + 4), BTN_OBJ((base) + 5), BTN_OBJ((base) + 6), BTN_OBJ((base) + 7)

DIOBJECTDATAFORMAT_T t_47d040[164] = {
    /* Position axes (DIDOI_ASPECTPOSITION = 0x100) */
    AXIS_BLOCK(0x00ul, 0x18ul, 0x100ul),
    /* 4 POV hats */
    { &g_004aac28, 0x20ul, DI_POV_OPT, 0ul },
    { &g_004aac28, 0x24ul, DI_POV_OPT, 0ul },
    { &g_004aac28, 0x28ul, DI_POV_OPT, 0ul },
    { &g_004aac28, 0x2cul, DI_POV_OPT, 0ul },
    /* 128 buttons at DIJOYSTATE2.rgbButtons[0..127] (0x30..0xaf) */
    BTN_ROW(0x30), BTN_ROW(0x38), BTN_ROW(0x40), BTN_ROW(0x48),
    BTN_ROW(0x50), BTN_ROW(0x58), BTN_ROW(0x60), BTN_ROW(0x68),
    BTN_ROW(0x70), BTN_ROW(0x78), BTN_ROW(0x80), BTN_ROW(0x88),
    BTN_ROW(0x90), BTN_ROW(0x98), BTN_ROW(0xa0), BTN_ROW(0xa8),
    /* Velocity (0x200), Acceleration (0x300), and Force (0x400) axes */
    AXIS_BLOCK(0xb0ul, 0x18ul, 0x200ul),
    AXIS_BLOCK(0xd0ul, 0x18ul, 0x300ul),
    AXIS_BLOCK(0xf0ul, 0x18ul, 0x400ul)
};

DIDATAFORMAT_T g_0047da80 = {
    24ul,    /* dwSize     = sizeof(DIDATAFORMAT) */
    16ul,    /* dwObjSize  = sizeof(DIOBJECTDATAFORMAT) */
    1ul,     /* dwFlags    = DIDF_ABSAXIS */
    0x110ul, /* dwDataSize = sizeof(DIJOYSTATE2) (272 B) */
    164ul,   /* dwNumObjs  = 164 (0xa4) */
    t_47d040
};

#undef BTN_ROW
#undef BTN_OBJ
#undef AXIS_BLOCK
#undef DI_BTN_OPT
#undef DI_POV_OPT
#undef DI_AXIS_OPT
