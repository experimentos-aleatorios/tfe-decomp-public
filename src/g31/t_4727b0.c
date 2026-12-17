/*
 * probes/r_4727b0/READABLE.c -- Clean C reconstruction of 0x004727b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004727b0..0x00472851 (161 B code / 176 B span), TU 31.
 * - Semantics: Brings up the DirectDraw2 side of a graphics object. If the
 *   object is already initialized (device != NULL) the function returns 1.
 *   Otherwise it initializes the graphic system (fn_479c40), queries
 *   IDirectDraw2 on the device (vtable slot 0) and creates a clipper
 *   (vtable slot 4). Every failing step is reported through fn_45b2b0 with
 *   the level 7 and the HRESULT text from fn_471770, and the function
 *   returns 0; success returns 1.
 * - Inputs: self (GfxObj *, passed in ECX).
 *   Fields used: 0x00 device, 0x04 IDirectDraw2, 0x0c clipper, 0x14 init arg.
 * - Globals: g_004aa650 (IID_IDirectDraw2), g_004bc534 / g_004bc54c /
 *   g_004bc56c (the three log format strings).
 * - Externals: fn_479c40 (init graphic system), fn_471770 (HRESULT -> text),
 *   fn_45b2b0 (logger).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 161/161 B code (176 B span), 0 differing bytes,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct IID {
    unsigned long data1;
    unsigned short data2;
    unsigned short data3;
    unsigned char data4[8];
} IID;

typedef struct IDirectDraw2Vtbl {
    int (__stdcall *QueryInterface)(void *self, const IID *iid, void **out);
    void *add_ref;
    void *release;
    void *test_coop;
    int (__stdcall *CreateClipper)(void *self, unsigned long flags, void **clipper, unsigned long flags2);
} IDirectDraw2Vtbl;

typedef struct IDirectDraw2 {
    IDirectDraw2Vtbl *vtbl;
} IDirectDraw2;

typedef struct GfxObj {
    IDirectDraw2 *device;      /* 0x00: the graphic device          */
    IDirectDraw2 *dd2;         /* 0x04: queried IDirectDraw2        */
    int field_8;               /* 0x08 */
    void *clipper;             /* 0x0c: created clipper             */
    int field_10;              /* 0x10 */
    void *init_arg;            /* 0x14: argument for the init call  */
} GfxObj;

extern int __stdcall fn_479c40(void *init_arg, GfxObj *self, int flags);
extern const char *__fastcall fn_471770(int hr);
extern void __cdecl fn_45b2b0(int level, const char *fmt, const char *msg);

extern const IID g_004aa650;
extern const char g_004bc534[];
extern const char g_004bc54c[];
extern const char g_004bc56c[];

int __fastcall t_4727b0(GfxObj *self)
{
    int hr;

    if (self->device == 0) {
        hr = fn_479c40(self->init_arg, self, 0);
        if (hr != 0) {
            fn_45b2b0(7, g_004bc56c, fn_471770(hr));
            return 0;
        }

        hr = self->device->vtbl->QueryInterface(self->device, &g_004aa650, (void **)&self->dd2);
        if (hr != 0) {
            fn_45b2b0(7, g_004bc54c, fn_471770(hr));
            return 0;
        }

        hr = self->dd2->vtbl->CreateClipper(self->dd2, 0, &self->clipper, 0);
        if (hr != 0) {
            fn_45b2b0(7, g_004bc534, fn_471770(hr));
            return 0;
        }
    }

    return 1;
}
