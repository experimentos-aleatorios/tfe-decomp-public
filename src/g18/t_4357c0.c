/*
 * probes/r_4357c0/READABLE.c -- Clean C reconstruction of 0x004357c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004357c0 (TU 18, 156 B code / 160 B span).
 * - Semantics: resets game/session state. Clears the 0x1db7-dword buffer at
 *   g_00a2fac0, zeroes g_004c63f0, initializes two subsystems via fn_43b010
 *   (ecx = 0x00a380c0, 0x00a4a058), runs several init/shutdown helpers,
 *   clears g_00a2fac0 again, runs three more helpers, then zeroes a block of
 *   state globals. If the byte at *g_004b5c58 has bit 3 set, also clears
 *   g_004c63e4.
 * - Globals: g_00a2fac0 buffer, g_004b5c58 byte pointer, various state dwords.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 160/160 B span, 156 B code, 0 differing bytes, PASS.
 *   lawcheck --strict-code CLEAN. verify.py --plant PLANT OK.
 */

extern unsigned int g_00a2fac0[0x1db7];
extern unsigned int g_004c63f0;
extern unsigned int g_004c64ac;
extern unsigned char g_004c63e0;
extern unsigned int g_004c64b8;
extern unsigned int g_004c63dc;
extern unsigned int g_004c63e4;
extern unsigned int g_004c6548;
extern unsigned int g_004c6544;
extern unsigned int g_00a371c0;
extern unsigned char *g_004b5c58;

extern void __fastcall fn_43b010(void *p);
extern void __fastcall fn_450470(void);
extern void __fastcall fn_42e420(void);
extern void __fastcall fn_422d10(void);
extern void __fastcall fn_411190(void);
extern void __fastcall fn_44a3c0(void);
extern void __fastcall fn_438d30(void);
extern void __fastcall fn_412200(void);

void __fastcall t_4357c0(void)
{
    int i;

    for (i = 0; i < 0x1db7; i++) {
        g_00a2fac0[i] = 0;
    }

    g_004c63f0 = 0;
    fn_43b010(&g_00a2fac0[0x8600 / 4]);  /* 0x00a380c0 */
    fn_43b010(&g_00a2fac0[0x1a598 / 4]); /* 0x00a4a058 */
    fn_450470();
    fn_42e420();
    fn_422d10();
    fn_411190();

    for (i = 0; i < 0x1db7; i++) {
        g_00a2fac0[i] = 0;
    }

    fn_44a3c0();
    fn_438d30();
    fn_412200();

    g_004c64ac = 0;
    g_004c63e0 = 0;
    g_004c64b8 = 0;
    g_004c63dc = 0;

    if (g_004b5c58[0] & 8) {
        g_004c63e4 = 0;
    }

    g_004c6548 = 0;
    g_004c6544 = 0;
    g_00a371c0 = 0;
}
