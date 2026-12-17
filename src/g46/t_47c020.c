/*
 * src/g46/t_47c020.c -- Clean C reconstruction of DirectInput c_dfDIKeyboard
 *                       (PC.EXE VA 0x0047c020..0x0047d038, TU 46, 4120 B).
 *
 * PORT NOTES:
 * - DirectInput 5.0's `dinput.lib` emits `c_dfDIKeyboard` directly into `.text`
 *   via `#pragma data_seg(".text")`: 256 `DIOBJECTDATAFORMAT` entries (`t_47c020`,
 *   0x0047c020..0x0047d020, referencing `GUID_Key` at `g_004aac18`) followed by
 *   the 24-byte `DIDATAFORMAT` descriptor (`g_0047d020`, 0x0047d020..0x0047d038,
 *   referenced by `src/g28/t_46c260.c`).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#pragma data_seg(".text")

#include <stddef.h>

extern unsigned char g_004aac18; /* GUID_Key (.rdata) */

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

/* DIDFT_OPTIONAL (0x80000000) | DIDFT_BUTTON (0x0c) | DIDFT_MAKEINSTANCE(n) */
#define KEY_OBJ(n) { &g_004aac18, (unsigned long)(n), \
                     (unsigned long)(0x8000000cul | ((unsigned long)(n) << 8)), 0ul }

#define KEY_ROW(base) \
    KEY_OBJ((base) + 0), KEY_OBJ((base) + 1), KEY_OBJ((base) + 2), KEY_OBJ((base) + 3), \
    KEY_OBJ((base) + 4), KEY_OBJ((base) + 5), KEY_OBJ((base) + 6), KEY_OBJ((base) + 7)

DIOBJECTDATAFORMAT_T t_47c020[256] = {
    KEY_ROW(0x00), KEY_ROW(0x08), KEY_ROW(0x10), KEY_ROW(0x18),
    KEY_ROW(0x20), KEY_ROW(0x28), KEY_ROW(0x30), KEY_ROW(0x38),
    KEY_ROW(0x40), KEY_ROW(0x48), KEY_ROW(0x50), KEY_ROW(0x58),
    KEY_ROW(0x60), KEY_ROW(0x68), KEY_ROW(0x70), KEY_ROW(0x78),
    KEY_ROW(0x80), KEY_ROW(0x88), KEY_ROW(0x90), KEY_ROW(0x98),
    KEY_ROW(0xa0), KEY_ROW(0xa8), KEY_ROW(0xb0), KEY_ROW(0xb8),
    KEY_ROW(0xc0), KEY_ROW(0xc8), KEY_ROW(0xd0), KEY_ROW(0xd8),
    KEY_ROW(0xe0), KEY_ROW(0xe8), KEY_ROW(0xf0), KEY_ROW(0xf8)
};

DIDATAFORMAT_T g_0047d020 = {
    24ul,   /* dwSize     = sizeof(DIDATAFORMAT) */
    16ul,   /* dwObjSize  = sizeof(DIOBJECTDATAFORMAT) */
    2ul,    /* dwFlags    = DIDF_RELAXIS */
    256ul,  /* dwDataSize = 256 key bytes */
    256ul,  /* dwNumObjs  = 256 */
    t_47c020
};

#undef KEY_ROW
#undef KEY_OBJ
