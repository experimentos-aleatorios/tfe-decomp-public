/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00438c00..0x00438d25 (293 B code / 304 B span, TU 19).
 * - Refreshes active sound/channel slots when global flags have bits 0x1e0 set.
 */

typedef struct SlotRec {
    short idx;
    short pad2;
    char pad4[12];
} SlotRec;

typedef struct AnimRec {
    char pad0[4];
    int flags4;
    char pad8[28];
} AnimRec;

extern unsigned int *g_004b5c58;
extern int g_004c64a0;
extern short g_00a2d8c0[];
extern SlotRec g_00a2e0c0[256];
extern AnimRec *g_00a2fa00;

extern void __fastcall fn_438830(void);
extern void __fastcall fn_4387e0(void);
extern void __fastcall fn_4388b0(short idx);
extern short __fastcall fn_438a50(short idx, short value);

void __fastcall t_438c00(void)
{
    unsigned int flags;
    int count;
    short fill;
    int i;
    SlotRec *p;

    flags = *g_004b5c58;
    if (!(flags & 0x1e0))
        return;

    if ((flags & 0x20) && !(flags & 0x100))
        fn_438830();

    fn_4387e0();

    count = g_004c64a0;
    fill = 0;
    i = 0;

check:
    if (count == 0)
    {
        if (fill == 0)
            goto cleanup;
    }

    if (i >= 256)
        return;

    p = &g_00a2e0c0[i];
    while (1)
    {
        short f0 = p->idx;
        if (f0 == -1)
            break;
        {
            int cond = (g_00a2fa00[(short)f0].flags4 == 0);
            if (cond & 0x20000000)
                break;
        }
        {
            int arg = i;
            i++;
            p++;
            fn_4388b0((short)arg);
        }
        if ((int)p < (int)(g_00a2e0c0 + 256))
            continue;
        break;
    }

    if (i >= 256)
        return;

    if (fill == 0)
    {
        count--;
        fill = (short)(((*g_004b5c58 & 0x80) != 0) ? 1 : 2);
    }

    {
        short param = g_00a2d8c0[count];
        fill--;
        if (fn_438a50((short)i, param) == 0)
        {
            fill = 0;
            goto check;
        }
    }
    i++;
    goto check;

cleanup:
    if (i >= 256)
        return;
    p = &g_00a2e0c0[i];
    while (1)
    {
        short f0 = p->idx;
        if (f0 != -1)
        {
            if (g_00a2fa00[(short)f0].flags4 & 0x20000000)
                fn_4388b0((short)i);
            else
                p->idx = -1;
        }
        p++;
        i++;
        if ((int)p < (int)(g_00a2e0c0 + 256))
            continue;
        break;
    }
}
