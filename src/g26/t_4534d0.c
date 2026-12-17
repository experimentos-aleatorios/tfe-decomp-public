/*
 * probes/r_4534d0/cand.c -- Clean C reconstruction of 0x004534d0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004534d0 (TU 26, GAME).
 * - Semantics: Timer-delta trig scaling. rem = (g_004c6538 - self+0x150) % 4000;
 *   idx1 = ((rem*9)<<17)/4000 & 0xFFFF; idx2 = (rem<<16)/4000;
 *   if (idx2>=0x4000) clear bit 0x0820 at self+0x154;
 *   result = (((0x4000 - (short)fn_40d010(idx2)) * (short)fn_40cff0(idx1)) >> 10) * scale >> 18.
 */
#include <stddef.h>

typedef struct Obj4534d0 {
    unsigned char pad0[0x150];
    int field_150;
    unsigned short field_154;
} Obj4534d0;

extern int g_004c6538;
extern short __fastcall fn_40d010(int x);
extern short __fastcall fn_40cff0(int x);

int __fastcall t_4534d0(Obj4534d0 *self, int scale)
{
    int rem;
    int idx1;
    int idx2;
    int s;

    rem = (g_004c6538 - self->field_150) % 4000;
    idx1 = (rem * 9 * 131072) / 4000;
    idx1 = idx1 & 0xFFFF;
    idx2 = (rem * 65536) / 4000;

    if (idx2 >= 0x4000) {
        self->field_154 &= 0xF7DF;
    }

    s = (0x4000 - (short)fn_40d010(idx2)) * (short)fn_40cff0(idx1);
    return (s >> 10) * scale >> 18;
}
