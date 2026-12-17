/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00435de0..0x00435ff6 (544 B span, 535 B code, TU 18, GAME).
 * Semantics: Main game-state reset/init routine. Clears globals, conditionally
 * resets g_004c63e4 based on *g_004b5c58 flags, calls init subsystems,
 * initializes active object g_00a2fac0[0] if present, then post-init cleanup
 * and timer alignment to multiples of 30.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Slot32 {
    unsigned int field_00;
    unsigned char pad04[0x1C];
} Slot32;

typedef struct GameObj {
    unsigned char pad00[0x20];
    unsigned int  field_20;        /* +0x20 */
    unsigned char pad24[0x1F4];
    unsigned short field_218;      /* +0x218 */
    unsigned short field_21A;      /* +0x21A */
    unsigned short field_21C;      /* +0x21C */
    unsigned short field_21E;      /* +0x21E */
    unsigned short field_220;      /* +0x220 */
    unsigned short field_222;      /* +0x222 */
    unsigned short field_224;      /* +0x224 */
    unsigned char  pad226[0x92];
    unsigned short field_2B8;      /* +0x2B8 */
    unsigned char  pad2BA[0x38];
    unsigned char  field_2F2;      /* +0x2F2 */
    unsigned char  pad2F3[0x31];
    unsigned int   field_324;      /* +0x324 */
    unsigned int   field_328;      /* +0x328 */
    unsigned int   field_32C;      /* +0x32C */
    unsigned int   field_330;      /* +0x330 */
} GameObj;

typedef struct Cfg {
    unsigned int   flags0;         /* +0x00 */
    unsigned char  pad04[0x10];
    unsigned char  flags14;        /* +0x14 */
    unsigned char  pad15[0x0F];
    unsigned short field_24;       /* +0x24 */
    unsigned char  pad26[0x14];
    unsigned short field_3A;       /* +0x3A */
    unsigned short field_3C;       /* +0x3C */
    unsigned short field_3E;       /* +0x3E */
    unsigned short field_40;       /* +0x40 */
    unsigned char  pad42[0x04];
    unsigned short field_46;       /* +0x46 */
    unsigned short field_48;       /* +0x48 */
} Cfg;

extern void __fastcall fn_44daf0(void);
extern void __fastcall fn_4353c0(void);
extern void __fastcall fn_435210(void);
extern void __fastcall fn_4489d0(void);
extern void __fastcall fn_449410(void);
extern void __fastcall fn_44f640(int mode, int param2, int param3);
extern void __fastcall fn_44a250(GameObj *obj, int param2);
extern void __fastcall fn_4322a0(GameObj *obj, int param2, int count);
extern void __fastcall fn_412200(void);
extern void __fastcall fn_458300(int param1, int param2);
extern void __fastcall fn_422cc0(void);

extern Cfg *g_004b5c58;
extern int g_004c63c4;
extern int g_004c63dc;
extern unsigned char g_004c63e0;
extern unsigned int g_004c63e4;
extern int g_004c64a4;
extern unsigned int g_004c64b8;
extern unsigned int g_004c64c4;
extern int g_004c6538;
extern int g_004c6540;
extern int g_004c6544;
extern int g_004c6548;
extern int g_004c654c;
extern int g_004c6550;
extern int g_004c6554;

extern int g_00a2d384;
extern int g_00a2da50;
extern unsigned int g_00a2fac0[0x1db7];
extern Slot32 g_00a30c00[512];
extern unsigned char g_00a366d8;
extern unsigned char g_00a366db;
extern unsigned int g_00a3719c;
extern unsigned int g_00a371a0;
extern unsigned short g_00a68fc4;
extern unsigned short g_00a68fc6;
extern unsigned char g_00a69008;
extern unsigned char g_00a69009;
extern unsigned char g_00a6900a;
extern unsigned char g_00a6900b;
extern unsigned char g_00a69288;

void __fastcall t_435de0(void)
{
    Cfg *cfg;
    GameObj *obj;

    fn_44daf0();
    cfg = g_004b5c58;

    g_00a2da50 = 0;
    g_004c63e0 = 0;
    g_004c64b8 = 0;
    g_004c63dc = 0;
    g_004c63c4 = 0;
    g_00a69288 = 0;

    if (cfg->flags0 & 8) {
        g_004c63e4 = 0;
    }

    g_00a2d384 = 0;
    g_004c6554 = 0;
    g_004c6540 = 0;
    g_004c6548 = 0;
    g_004c6544 = 0;

    fn_44f640(0, cfg->flags0 & 8, 0);
    fn_4353c0();
    fn_435210();
    g_00a366d8 = 0;
    fn_4489d0();
    fn_449410();

    obj = (GameObj *)g_00a2fac0[0];
    if (obj != 0) {
        unsigned int idx;
        idx = (unsigned int)obj->field_2F2;
        obj->field_20 = g_00a30c00[idx].field_00;
        fn_44f640(0, g_004b5c58->flags0 & 8, 0);
        obj->field_324 = g_004c6538;
        obj->field_32C = g_004c6538;
        obj->field_328 = g_004c6538;
        obj->field_330 = g_004c6538;
        obj->field_224 = 0;
        obj->field_222 = 0;
        obj->field_220 = 0;
        obj->field_21C = 0;
        obj->field_21A = 0;
        obj->field_218 = 0;
        obj->field_2B8 = 0;
        fn_44a250(obj, 0);
        fn_4322a0(obj, 0, 4);
    }

    fn_412200();
    g_00a366db = 1;
    fn_458300(0xB00, 0xBEA);
    fn_422cc0();

    cfg = g_004b5c58;
    g_004c64a4 = 0;
    g_004c64c4 = 0;
    g_00a3719c = 0;
    g_00a371a0 = 0;
    g_00a69008 = 10;
    g_00a69009 = 1;

    if (cfg->flags14 & 1) {
        int rem;
        rem = (short)cfg->field_48 % 30;
        if (rem != 0) {
            g_00a6900b = (unsigned char)rem;
            cfg->field_48 = (unsigned short)(cfg->field_48 - (unsigned short)(unsigned char)rem);
            cfg = g_004b5c58;
        }
    }

    if (cfg->flags14 & 4) {
        int rem;
        rem = (short)cfg->field_46 % 30;
        if (rem != 0) {
            unsigned short ax;
            g_00a6900a = (unsigned char)rem;
            ax = (unsigned short)(unsigned char)rem;
            cfg->field_46 = (unsigned short)(cfg->field_46 - ax);
            cfg = g_004b5c58;
        }
    }

    g_00a68fc6 = 0;
    g_00a68fc4 = 0;
    cfg->field_3A = 0;
    g_004b5c58->field_3C = 0;
    g_004b5c58->field_3E = 0;
    g_004b5c58->field_40 = 0;
    g_004b5c58->field_24 = 0;

    g_004c654c = g_004c6554;
    g_004c6550 = g_004c6554;
}
