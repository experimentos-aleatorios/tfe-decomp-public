/* PORT NOTES */
struct G00A68FC4 { short flags; short pad_02; };
extern int g_004c6560;
extern struct G00A68FC4 g_00a68fc4;
extern short g_00a68fde;
extern short g_00a68fe0;
extern short g_00a68fe2;
extern unsigned short g_00a690e6[];
extern void __fastcall fn_458ac0(int ecx, int edx);
extern void __fastcall fn_412500(short index, short param2, int flag);
void __fastcall t_413bf0(void)
{
    unsigned int flags;
    flags = *(unsigned int *)&g_00a68fc4;
    if ((short)(flags & 0x3000u) != 0) {
        if ((*(int *)((char *)g_004c6560 + 0x248) & 0x780000) != 0) {
            g_00a68fe0 = 0x12c;
            g_00a68fc4.flags &= (short)0xcfff;
            return;
        }
    }
    if ((short)(flags & 0x1000u) != 0) {
        short *p = &g_00a68fe0;
        *p = *p + (short)0xFFF0;
        if (*p <= 0xf0) {
            flags = (flags & ~0x1000u) | 0x2000u;
            *p = 0xf0;
            g_00a68fc4.flags = (short)flags;
            g_00a68fe2 = 0x32;
        }
        fn_458ac0(0xa0, *p);
        fn_412500(g_00a68fde, (short)(g_00a690e6[g_00a68fde] >> 1), 0);
        flags = *(unsigned int *)&g_00a68fc4;
    }
    if ((short)(flags & 0x2000u) != 0) {
        if (g_00a68fe2 != 0) {
            g_00a68fe2--;
        } else {
            g_00a68fe0 = g_00a68fe0 + 16;
            if (g_00a68fe0 >= 0x12c) {
                g_00a68fc4.flags &= (short)0xdfff;
                g_00a68fe0 = 0x12c;
            }
        }
        fn_458ac0(0xa0, g_00a68fe0);
        fn_412500(g_00a68fde, (short)(g_00a690e6[g_00a68fde] >> 1), 0);
    }
}
