/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004126d0..0x00412931 (TU 2, 609 B code).
 * - __fastcall: ecx=timer value (ebp), edx unused, 3 stack args (a1,a2,a3).
 * - Displays a countdown timer as MM:SS digits via helper calls.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct SoundGlobals {
    u32 flags;
    u8  pad4[2];
    u8  byte6;
} SoundGlobals;

extern short g_00a366ce;
extern SoundGlobals *g_004b5c58;
extern int g_004c63d8;
extern short g_004c6558;
extern int g_004c6560;
extern int g_00a371a4;
extern short g_00a371e0;
extern short g_00a37c82;
extern int g_00a366c4;

extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern void __fastcall fn_42f560(int a, int b, int c);
extern void __fastcall fn_412940(int digit, int x, int a1, int esi, int a3);
extern void __fastcall fn_4129b0(int x, int y, int esi, int a3);

void __fastcall t_4126d0(int val, int unused_edx, int a1, int a2, int a3)
{
    int arr[4];
    int ebx;
    int minutes;
    int seconds;
    int esi;
    SoundGlobals *sg;
    int edi;

    (void)unused_edx;

    if (g_00a366ce != 0) {
        return;
    }

    sg = g_004b5c58;
    if (sg->flags & 0x202000) {
        return;
    }

    minutes = val / 60;
    seconds = val - minutes * 60;
    arr[0] = minutes / 10;
    arr[1] = minutes % 10;
    arr[2] = seconds / 10;
    arr[3] = seconds % 10;

    if (val == 10 && g_004c63d8 != 10) {
        fn_42e740((int)g_00a37c82, 0x2666, 2, 0);
        sg = g_004b5c58;
    }

    if (val <= 5 && val != g_004c63d8) {
        fn_42e740((int)g_00a37c82, 0x2666, 2, 0);
        sg = g_004b5c58;
    }

    if (val <= 4) {
        esi = ((8 - val) * a2) / 4;
        if (val == 0) {
            short ax = g_004c6558;
            if (ax == 5 || ax == 13 || ax == 14 ||
                (ax == 4 && ((u8 *)g_004c6560)[0x2f2] == 0)) {
                if (ax == 5 || ax == 13) {
                    if (sg->byte6 <= 1) {
                        u32 flags = sg->flags;
                        g_00a371a4 = 2;
                        if (!(flags & 0x1000000)) {
                            goto set_flag;
                        }
                    }
                    g_00a371a4 = 7;
set_flag:
                    sg->flags |= 0x200000;
                    g_00a371e0 = 30;
                }
                fn_42f560(g_004c6560, 0x12, 0x100000);
            }
        }
    } else {
        esi = a2;
    }

    ebx = esi / 2;
    edi = 0xa0;
    g_00a366c4 = val;

    edi -= (ebx * 5 + esi * 4) / 2;

    fn_412940(arr[0], edi, a1, esi, a3);
    edi += esi + ebx;
    fn_412940(arr[1], edi, a1, esi, a3);

    {
        int ecx2 = esi * 2 - (esi / 4) + a1;
        int eax2 = (esi / 16) * 2;
        int ecx3 = edi - eax2 + esi + ebx;
        fn_4129b0(ecx3, ecx2, esi, a3);
    }

    edi += esi + ebx * 2;
    fn_412940(arr[2], edi, a1, esi, a3);
    edi += esi + ebx;
    fn_412940(arr[3], edi, a1, esi, a3);

    g_004c63d8 = val;
}