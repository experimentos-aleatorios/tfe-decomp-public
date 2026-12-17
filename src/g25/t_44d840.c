/*
 * probes/r_44d840/READABLE.c -- Clean C reconstruction of 0x0044d840
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d840..0x0044d900 (189 B code / 192 B span, TU 25)
 * - Semantics: Initializes fields on the global object pointed to by g_004b5c58,
 *   clears g_004c6528, sets bit 0x02000000 in field_00, then calls fn_44d7b0,
 *   fn_44d7e0 and tail-calls fn_44d830.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj44d840 {
    unsigned int field_00;
    unsigned char field_04;
    unsigned char field_05;
    unsigned char pad06;
    unsigned char field_07;
    unsigned short field_08;
    unsigned short field_0a;
    unsigned short field_0c;
    unsigned char pad0e[4];
    unsigned short field_12;
    unsigned char pad14;
    unsigned char field_15;
    unsigned char field_16;
    unsigned char field_17;
    unsigned char pad18[72];
    unsigned char field_60;
    unsigned char field_61;
    unsigned char field_62;
    unsigned char field_63;
    unsigned char pad64[4];
    unsigned short field_68;
} Obj44d840;

extern Obj44d840 *g_004b5c58;
extern unsigned int g_004c6528;

extern void __fastcall fn_44d7b0(void);
extern void __fastcall fn_44d7e0(void);
extern void __fastcall fn_44d830(void);

void __fastcall t_44d840(void)
{
    g_004b5c58->field_62 = 3;
    g_004b5c58->field_04 = 2;
    g_004b5c58->field_05 = 0x12;
    g_004b5c58->field_61 = 1;
    g_004b5c58->field_60 = 0;
    g_004b5c58->field_08 = 0x80;
    g_004b5c58->field_0a = 0x80;
    g_004b5c58->field_0c = 0x80;
    g_004b5c58->field_12 = 0x80;
    g_004b5c58->field_68 = 0x80;
    g_004b5c58->field_63 = 0xff;
    g_004b5c58->field_15 = 0;
    g_004b5c58->field_00 = 0;
    g_004c6528 = 0;
    g_004b5c58->field_17 = 0;
    g_004b5c58->field_16 = 0;
    g_004b5c58->field_07 = 0;
    g_004b5c58->field_00 |= 0x2000000;
    fn_44d7b0();
    fn_44d7e0();
    fn_44d830();
}
