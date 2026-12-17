/*
 * probes/r_4659f0/READABLE.c -- Clean C reconstruction of 0x004659f0 (100 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004659f0..0x00465a54 (TU 28, 100 B code / 112 B span).
 * - Semantics: Asks the DirectDraw-like palette interface at this+0x5e0 to
 *   create a palette. mode 1 selects flags 0x01|0x08, mode 2 selects
 *   0x44|0x08; any other mode or a NULL object/data returns 0. On an error
 *   the HRESULT is translated by fn_4794e0 and logged through fn_45b2b0
 *   with the literal at g_004b7a6c. Returns the created palette pointer.
 * - Verification: screen.py RESULT: PASS (built=112, target_code=100,
 *   target_span=112, differing=0); lawcheck --strict-code CLEAN;
 *   verify.py --plant PLANT OK.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct DDrawPalette DDrawPalette;

typedef struct DDrawPaletteVtbl {
    void *reserved[5];
    int (__stdcall *CreatePalette)(DDrawPalette *self, int flags, void *data, void **palette, int unused);
} DDrawPaletteVtbl;

struct DDrawPalette {
    DDrawPaletteVtbl *vtbl;
};

typedef struct DrawDevice {
    unsigned char reserved[0x5e0];
    DDrawPalette *paletteInterface;
} DrawDevice;

extern void * __fastcall fn_4794e0(int hr);
extern void __cdecl fn_45b2b0(int level, const char *fmt, ...);
extern const char g_004b7a6c[];

void * __fastcall t_4659f0(DrawDevice *dev, int mode, void *data)
{
    void *palette;
    DDrawPalette *ddpal;
    int hr;

    if (dev == 0 || data == 0)
        return 0;

    switch (mode) {
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 0x44;
        break;
    default:
        return 0;
    }

    ddpal = dev->paletteInterface;
    hr = ddpal->vtbl->CreatePalette(ddpal, mode | 8, data, &palette, 0);
    if (hr != 0)
        fn_45b2b0(0, g_004b7a6c, fn_4794e0(hr));

    return palette;
}
