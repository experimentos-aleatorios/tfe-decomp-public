/*
 * probes/r_42e7c0/cand.c -- Clean C reconstruction of 0x0042e7c0 (132 B code / 144 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e7c0 (TU 14, GAME).
 * - __fastcall: ecx=idx, edx=param2 (short), stack: arg3, arg4 (short), arg5 (ret 0xC).
 * - Slot table g_00a37774, stride 12 bytes; flag word at +8, bit 0 tested.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct SlotEntry {
    void *desc;
    int field4;
    unsigned short flags;
    unsigned short pad;
} SlotEntry; /* sizeof == 12 */

typedef struct SlotFlag {
    unsigned char flag;
    unsigned char pad[11];
} SlotFlag; /* sizeof == 12, at +0xa3777c */

extern SlotEntry g_00a37774[];
extern SlotFlag  g_00a3777c[];

extern int  __fastcall fn_42e660(int idx, int arg4, int arg5);
extern int  __fastcall fn_42e850(SlotEntry *entry, short param2, int arg3, int arg4, int arg5);
extern void __fastcall fn_418b20(int a, int b, int c);

void __fastcall t_42e7c0(int idx, short param2, int arg3, int arg4, int arg5)
{
    int saved_idx;
    short saved_p2;

    saved_p2 = param2;
    saved_idx = idx;
    if (idx == 0)
        return;
    if ((g_00a37774[idx].flags & 1) == 0)
        return;

    if (fn_42e660(idx, arg4, arg5) != 0)
        return;

    if (fn_42e850(&g_00a37774[idx], saved_p2, arg3, arg4, arg5) != 0)
        return;

    {
        int xy;
        int prim;
        short a4s;

        a4s = arg4;
        xy = (int)arg3;
        xy = xy << 8;
        xy = xy + a4s;
        prim = saved_idx << 16;
        xy = xy << 8;
        xy = xy + 0x40;
        prim = prim + ((unsigned short)saved_p2);
        fn_418b20(prim, xy, arg5);
    }
}
