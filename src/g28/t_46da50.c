/*
 * probes/r_46da50/cand.c -- Clean C reconstruction of 0x0046da50 (85 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046da50..0x0046dab0 (TU 28, GAME).
 */

typedef struct Slot {
    int field0;
    int field4;
    int field8;
    int fieldC;
} Slot; /* sizeof == 0x10 */

extern int g_00a84144;
extern int g_00a84240;
extern Slot g_00a82ce0[];

extern void __fastcall fn_46dab0(int idx);
extern void __fastcall fn_46dc80(void);

void __fastcall t_46da50(int arg)
{
    int idx;

    for (;;) {
        idx = g_00a84144;
        if (g_00a82ce0[idx].field0 == arg) {
            fn_46dab0(idx);
            return;
        }
        if (g_00a82ce0[idx].field4 != arg)
            return;
        fn_46dc80();
        idx = g_00a84144;
        idx = idx + 1;
        g_00a84144 = idx;
        if (idx >= g_00a84240) {
            g_00a84144 = 0;
            idx = 0;
        }
    }
}
