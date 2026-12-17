/* PORT NOTES */
extern int g_004c6560;
extern struct { short flags; short pad_02; } g_00a68fc4;
extern short g_00a68fd0;
extern short g_00a68fd2;
extern unsigned int *g_004b5c58;

extern void __fastcall fn_412500(short index, short param2, int flag);
extern void __fastcall fn_4125f0(int a, int b, int c, int d, int e);
extern void __fastcall fn_458ac0(int width, int height);

void __fastcall t_413d10(int param)
{
    if (g_004c6560 == 0)
        return;

    if (*(unsigned char *)&g_00a68fc4 & 0x08)
    {
        g_00a68fd0 = (short)(g_00a68fd0 + 8);
        if (g_00a68fd0 < 0x3A)
            goto common;

        {
            int tmp = *(int *)&g_00a68fc4;
            g_00a68fd0 = 0x3A;
            tmp &= ~0x08;
            g_00a68fd2 = 0x32;
            tmp |= 0x10;
            g_00a68fc4.flags = (short)tmp;
        }
    }
    else
    {
        if (g_00a68fd2 != 0)
        {
            g_00a68fd2--;
        }
        else if (*(unsigned char *)&g_00a68fc4 & 0x10)
        {
            g_00a68fd0 = (short)(g_00a68fd0 - 8);
            if (g_00a68fd0 > 0)
                goto common;

            g_00a68fc4.flags = (short)(g_00a68fc4.flags & 0xFFEF);
            g_00a68fd0 = 0;
        }
    }

common:
    {
        unsigned char *p = (unsigned char *)g_004b5c58;
        int v = (int)g_00a68fd0 - 10;
        fn_4125f0(p[6], 3, 0x12A, v, param);
    }

    fn_458ac0(0x114, (int)g_00a68fd0);

    fn_412500(0x1E, 0x100, 0);
}
