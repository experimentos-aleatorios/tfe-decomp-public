/*
 * probes/r_44e4a0/READABLE.c -- Clean C reconstruction of 0x0044e4a0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044e4a0..0x0044e580 (TU 25, 214 B code / 224 B span).
 * - Semantics: If obj->field_1c is non-null, fills a 20-byte local clip rect
 *   and a 16-byte local quad of screen coordinates, calls render/setup helpers
 *   (fn_454b40, fn_458310 x2, fn_457140, fn_454bd0, fn_458470, fn_457680,
 *   fn_457140, fn_422bb0, fn_422cc0, fn_458480), clears byte g_00a2d4a5, then
 *   always calls fn_42ddb0 on self.  The extra `reserved` field on ClipRect
 *   accounts for the 0x24-byte stack frame in the original build.
 * - Globals: g_00a2d4a5 (byte flag), g_00a4a0b4 (palette/data object),
 *   g_0044d900 (data object passed to fn_458480).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 224/224 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Rect16 {
    short v[8];
} Rect16;

typedef struct ClipRect {
    short v[8];
    int reserved;
} ClipRect;

typedef struct Obj44e4a0 {
    char pad0[0x1c];
    void *field_1c;
    char field_20[1];
} Obj44e4a0;

extern unsigned char g_00a2d4a5;
extern char g_00a4a0b4;
extern char g_0044d900;

extern void __fastcall fn_454b40(void *dst, int a2, int a3, int a4, int a5);
extern void __fastcall fn_458310(void *p, unsigned char a2, int a3, int a4);
extern void __fastcall fn_457140(int a1);
extern void __fastcall fn_454bd0(void *p);
extern void __fastcall fn_458470(int a1);
extern void __fastcall fn_457680(void *a1, void *a2);
extern void __fastcall fn_422bb0(void);
extern void __fastcall fn_422cc0(void);
extern void __fastcall fn_458480(void *p);
extern void __fastcall fn_42ddb0(void *self);

void __fastcall t_44e4a0(Obj44e4a0 *self)
{
    Rect16 local04;
    ClipRect local14;

    if (self->field_1c != 0) {
        fn_454b40(&local14, 0, 0x100, 0x140, 0xF0);

        local04.v[0] = 0;
        local04.v[1] = 0x100;
        local04.v[2] = 0x140;
        local04.v[3] = 0xF0;
        local04.v[4] = 0x140;
        local04.v[5] = 0x100;
        local04.v[6] = 0x140;
        local04.v[7] = 0xF0;
        fn_458310(&local04, 0, 0, 0);

        fn_458310(&local04.v[4], 0, 0, 0);

        fn_457140(0);
        fn_454bd0(&g_00a4a0b4);
        fn_458470(2);
        fn_457680(&local04, &self->field_20);
        fn_457140(0);
        fn_422bb0();
        fn_422cc0();
        g_00a2d4a5 = 0;
        fn_458480(&g_0044d900);
    }

    fn_42ddb0(self);
}
