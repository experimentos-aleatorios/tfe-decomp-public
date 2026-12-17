/*
 * probes/r_47b920/READABLE.c -- Clean C reconstruction of 0x0047b920
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047b920 (259 B code / 272 B span, TU 45, GAME).
 * - Semantics: Initializes screen device. Calls fn_47b420 setup; if result < 0 returns 0.
 *   Calls fn_47b440(0, g_004b5c78, g_004b5c7c, 0, 0) to create device, stores handle in
 *   g_004c01c0; on failure logs "PVR : Cannot create screen device (%ld)" via fn_45b3c0
 *   and returns 0. On success populates g_004c01bc ScreenObj fields and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 272/272 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct ScreenObj {
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    char pad_48[0x1c];
    int field_64;
    int field_68;
    int field_6c;
} ScreenObj;

extern int g_004b5c78;
extern int g_004b5c7c;
extern ScreenObj *g_004c01bc;
extern int g_004c01c0;
extern int g_004c01c8;
extern int g_004c01cc;
extern int g_004c01d0;
extern int g_00546ad4;
extern const char g_004c0204[];

extern int __fastcall fn_45b3c0(const char *fmt, ...);
extern int __cdecl fn_47b420(int a, int b);
extern int __cdecl fn_47b440(int a, int b, int c, int d, int e);

int __fastcall t_47b920(void)
{
    int result;

    result = fn_47b420(0x47b890, 0x7bcee8);
    if (result < 0) {
        return 0;
    }

    result = fn_47b440(0, g_004b5c78, g_004b5c7c, 0, 0);
    g_004c01c0 = result;
    if (result < 0) {
        fn_45b3c0(g_004c0204, result);
        return 0;
    }

    g_004c01bc->field_00 = g_00546ad4;
    g_004c01bc->field_04 = 0;
    g_004c01bc->field_08 = 0;
    g_004c01bc->field_0c = 0;
    g_004c01bc->field_10 = g_004c01d0;
    g_004c01bc->field_14 = 0;
    g_004c01bc->field_18 = 0;
    g_004c01bc->field_64 = g_004c01c8;
    g_004c01bc->field_1c = 0;
    g_004c01bc->field_24 = 1;
    g_004c01bc->field_3c = 0;
    g_004c01bc->field_40 = 0;
    g_004c01bc->field_44 = 1;
    g_004c01bc->field_28 = 0;
    g_004c01bc->field_2c = 0;
    g_004c01bc->field_30 = 0;
    g_004c01bc->field_6c = g_004c01cc;

    return 1;
}
