/* probe variant A */

extern unsigned char *g_004b5c58;
extern int g_004c652c;
extern int g_004c6530;
extern int g_004c6540;
extern int g_004c6554;
extern int g_00a2d384;
extern int g_00a2d4a0;
extern unsigned char g_00a2d4a4;
extern int g_00a362d0;
extern unsigned int __fastcall fn_458300(void);

void __fastcall t_44db20(void)
{
    g_004c652c = 0;
    if (g_004b5c58[0] & 8) {
        g_00a2d4a0 = 0x200;
        g_004c6530 = 0;
        g_00a2d4a4 = 0;
        g_00a2d384 = 0;
        g_004c652c = g_00a362d0;
        fn_458300();
        g_004c6554 = g_004c6540;
        return fn_458300();
    }
    return 0;
}
