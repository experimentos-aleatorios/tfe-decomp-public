/*
 * src/g27/t_45c950.c -- Clean C reconstruction of 0x0045c950
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c950..0x0045cad0 (384 B span, TU 27, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */

/*
 * probes/r_45c950/cand.c -- reconstruction of PC.EXE 0x0045c950 (373 B).
 */

/* Object view used by the generic "release surface" helper (0x45d840). */
typedef struct Obj45d840 {
    unsigned char pad0[0x0c];
    void *field_0c;
    unsigned int field_10;
} Obj45d840;

/* A render surface / screen description object (primary or back buffer). */
typedef struct Screen {
    unsigned char pad0[0x04];
    int field_04;              /* width                                  */
    int field_08;              /* height                                 */
    void *field_0c;
    unsigned int field_10;
    unsigned char pad14[0x08];
    int field_1c;              /* pixel format                           */
    unsigned char pad20[0x0c];
    int field_2c;              /* driver-private handle                  */
} Screen;

typedef struct Obj472b70 {
    char pad0[0x564];
    int field_564;             /* active scanline width                  */
    char pad568[0x10];
    void *field_578;
    int field_57c;             /* fixed 512-wide (paletted) mode flag    */
} Obj472b70;

typedef struct This {
    void *vtbl;
    char pad4[0xa4];
    int field_a8;
    char pad_ac[0x9c];
    void *field_148;
} This;

typedef struct This4720c0 {
    unsigned char pad0[0x578];
    void *obj;
} This4720c0;

/* Video-mode state ("Var") shared by the whole LSYS video layer. */
typedef struct VideoObj {
    Screen *field_000;         /* primary screen                         */
    Screen *field_004;         /* back screen                            */
    int field_008;             /* currently committed mode key            */
    unsigned char pad00c[0x558];
    int field_564;             /* active scanline width                  */
    void *field_568;           /* half-height back buffer flag/pointer   */
    unsigned char pad56c[0x0c];
    void *field_578;
    int field_57c;             /* fixed 512-wide (paletted) mode flag    */
} VideoObj;

extern VideoObj g_00a86160;

extern const char g_004b6978[];  /* "Init Var->BackScreen failed"        */
extern const char g_004b6994[];  /* "Init Var->Screen failed"            */
extern const char g_004b69ac[];  /* "LSYS_SetVideoMode %ld %ld %ld"      */

extern int __fastcall fn_45c860(void);
extern int __cdecl fn_45b2b0(int level, const char *fmt, ...);
extern void __fastcall fn_45d840(Obj45d840 *obj);
extern void __fastcall fn_4720c0(This4720c0 *self);
extern int __fastcall fn_472000(This *self);
extern int __fastcall fn_472b70(Obj472b70 *self, int a2, int a3, int a4, int a5);
extern void __fastcall fn_471e70(int a1, int a2, int a3, int a4);
extern void __fastcall fn_45c780(VideoObj *self, int a2, int a3);
extern Screen *__fastcall fn_45d6d0(VideoObj *self, int width, int height,
                                   int bpp, int flags);

/*
 * Switch the video layer to the requested mode.  Returns 1 when the mode is
 * already active, otherwise rebuilds the primary (and, when applicable, the
 * back) screen and returns 0.
 */
int __fastcall t_45c950(VideoObj *self, int width, int height, int bpp, int mode)
{
    int key = mode & 0xff;
    int scanwidth;

    if (self == &g_00a86160)
        fn_45c860();

    scanwidth = self->field_57c ? 0x200 : (mode & 0xff00);

    if (self->field_000 != 0
        && key == self->field_008
        && width == self->field_000->field_04
        && height == self->field_000->field_08
        && bpp == self->field_000->field_1c
        && scanwidth == self->field_564)
        return 1;

    self->field_008 = key;

    if (self->field_004 != 0)
        fn_45d840((Obj45d840 *)self->field_004);
    self->field_004 = 0;

    if (self->field_000 != 0)
        fn_45d840((Obj45d840 *)self->field_000);
    self->field_000 = 0;

    fn_4720c0((This4720c0 *)self);

    if (fn_472b70((Obj472b70 *)self, width, height, bpp, mode) == 0) {
        fn_45b2b0(9, g_004b69ac, width, height, bpp);
        return 0;
    }

    self->field_000 = fn_45d6d0(self, width, height, bpp, 1);
    if (self->field_000 == 0) {
        fn_45b2b0(9, g_004b6994);
        return 0;
    }

    if (bpp == 8)
        fn_472000((This *)self);

    if (self == &g_00a86160)
        fn_471e70(0, 0, width, height);

    fn_45c780(self, self->field_000->field_2c, 8);

    if (self->field_008 != 1) {
        if (self->field_568 == 0)
            self->field_004 = fn_45d6d0(self, width, height, bpp, 2);
        else
            self->field_004 = fn_45d6d0(self, width, height, bpp, 8);
        if (self->field_004 == 0)
            fn_45b2b0(9, g_004b6978);
    }

    return 0;
}
