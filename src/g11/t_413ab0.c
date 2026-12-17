/* PORT NOTES: flag word viewed through shifted typed aliases; see t_413bf0.c */
struct ShiftedShort { short pad; short value; };
extern struct ShiftedShort g_00a68fc2;   /* value at 0xa68fc4 */
extern struct ShiftedShort g_00a68fd6;   /* value at 0xa68fd8 */
extern int g_004c6560;
extern unsigned short g_00a68fc4;
extern int g_00a68fd8;
extern short g_00a68fda;
extern short g_00a68fdc;
extern unsigned short g_00a690e6[];
extern short g_00a37cc2;
extern void __fastcall fn_412500(short index, short param2, int flag);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern void __fastcall fn_458ac0(int ecx, int edx);
void __fastcall t_413ab0(void)
{
    unsigned int flags;
    flags = *(unsigned int *)&g_00a68fc4;
    if ((short)(flags & 0x180u) != 0) {
        if ((*(int *)((char *)g_004c6560 + 0x248) & 0x780000) != 0) {
            g_00a68fda = (short)0xFFA0;
            g_00a68fc4 &= 0xfe7f;
            return;
        }
    }
    if (g_00a68fc4 & 0x80) {
        g_00a68fda = g_00a68fda + 16;
        if (g_00a68fda >= 0x60) {
            g_00a68fda = 0x60;
            g_00a68fc2.value &= ~0x80;
            g_00a68fc2.value |= 0x100;
            g_00a68fdc = 0x28;
            fn_42e740(g_00a37cc2, 0x2666, 2, 0);
        }
        fn_458ac0(0xa0, g_00a68fda);
        fn_412500(g_00a68fd8, (short)(g_00a690e6[g_00a68fd6.value] >> 1), 1);
        flags = *(unsigned int *)&g_00a68fc4;
    }
    if ((short)(flags & 0x100u) != 0) {
        if (g_00a68fdc != 0) {
            g_00a68fdc--;
        } else {
            short *p = &g_00a68fda;
            *p = *p + (short)0xFFF0;
            if (*p <= (short)0xFFA0) {
                g_00a68fc2.value &= 0xfeff;
                *p = (short)0xFFA0;
            }
        }
        fn_458ac0(0xa0, g_00a68fda);
        fn_412500(g_00a68fd8, (short)(g_00a690e6[g_00a68fd6.value] >> 1), 1);
    }
}
