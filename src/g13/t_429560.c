/*
 * probes/r_429560/READABLE.c -- Clean C reconstruction of 0x00429560 (241 B code / 256 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00429560..0x00429660 (TU 13, GAME).
 * - Semantics: If g_00a2d7e4 != 0x310, pushes a fullscreen (320x256) translucent/shaded
 *   quad via fn_4111d0 using low byte of field_44 as RGB, advances g_00a2d7cc (+0x28)
 *   and g_00a2d7e4 (+1), increments field_38, fades field_44 up to 0x80 while
 *   field_04 == 0 (transitioning to state 1 and calling fn_424b60 at tick 8), then
 *   fades field_44 back down to 0 and clears field_00 when complete.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 256/256 span (241 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant OK.
 */

typedef struct Obj429560 {
    short field_00;
    unsigned char pad_02[2];
    short field_04;
    unsigned char pad_06[0x0e];
    unsigned char field_14[0x24];
    short field_38;
    unsigned char pad_3a[0x0a];
    int field_44;
} Obj429560;

extern unsigned char *g_00a2d7cc;
extern int g_00a2d7e4;
extern int g_00a2d7ec;
extern unsigned short g_00a365de;
extern unsigned short g_00a36606;

extern void __fastcall fn_4111d0(
    unsigned char *a1, unsigned char a2,
    unsigned char c1, unsigned char c2, unsigned char c3,
    int a6, int a7, int a8, int a9,
    int a10, int a11, int a12, int a13,
    int a14, int a15, int a16, int a17,
    short a18, unsigned short a19, int a20
);

extern void __fastcall fn_424b60(void *p, int cmd, int color, int flags);

void __fastcall t_429560(Obj429560 *p)
{
    if (g_00a2d7e4 == 0x310) {
        return;
    }

    fn_4111d0(
        g_00a2d7cc, 1,
        (unsigned char)p->field_44, (unsigned char)p->field_44, (unsigned char)p->field_44,
        0, 0, 0x140, 0x100,
        0xc0, 0xd2, 0xc1, 0xd2,
        0xc0, 0xd3, 0xc1, 0xd3,
        (g_00a365de - 1) | 0x20,
        g_00a36606,
        g_00a2d7ec
    );

    g_00a2d7cc += 0x28;
    g_00a2d7e4++;

    p->field_38++;
    if (p->field_04 == 0) {
        if (p->field_44 != 0x80) {
            p->field_44 += 0x20;
        } else if (p->field_38 == 8) {
            p->field_04 = 1;
            fn_424b60(p->field_14, 0x1a, 0x808080, 0);
        }
    }
    if (p->field_04 == 1) {
        if (p->field_44 != 0) {
            p->field_44 -= 0x20;
            return;
        }
        p->field_00 = 0;
    }
}
