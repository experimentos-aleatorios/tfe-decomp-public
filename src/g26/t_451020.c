/*
 * probes/r_451020/READABLE.c -- Clean C reconstruction of 0x00451020 (246 B code / 256 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00451020..0x00451120 (TU 26, GAME).
 * - Semantics: Handles bounce/impact physics when (p->field_02 & 8) is set:
 *   halves horizontal velocities (field_24, field_28); if flag != 0 triggers SFX
 *   g_00a37c6c and sets field_26 = -1 - abs(field_26 * 2); otherwise damps field_26
 *   and field_38, stops motion if abs(a) < 8, else triggers SFX g_00a37c66 and
 *   increments field_40. If (p->field_02 & 8) == 0 and field_00 == 9, invokes
 *   fn_450b20 and queues an effect via fn_418ae0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 256/256 B (246 B code), 0 differing bytes, 6 relocs exact,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <stdlib.h>

typedef struct Obj451020 {
    short field_00;
    short field_02;
    unsigned char pad_04[0x10];
    short field_14;
    short field_16;
    short field_18;
    unsigned char pad_1a[0x0a];
    short field_24;
    short field_26;
    short field_28;
    unsigned char pad_2a[0x0e];
    short field_38;
    unsigned char pad_3a[0x06];
    int field_40;
} Obj451020;

extern short g_00a37c6c;
extern short g_00a37c66;

extern void __fastcall fn_418ae0(int a1, int a2, int a3);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern int __fastcall fn_450b20(Obj451020 *p);

void __fastcall t_451020(Obj451020 *p, int flag)
{
    int ret;

    if (p->field_02 & 8) {
        p->field_24 >>= 1;
        p->field_28 >>= 1;
        if (flag != 0) {
            fn_42e740(g_00a37c6c, 0x2666, 2, 0);
            p->field_26 = -1 - abs(p->field_26 * 2);
            return;
        }
        {
            int a;
            p->field_26 = (short)(p->field_26 >> 1) + (short)(p->field_26 >> 3) - p->field_26;
            p->field_38 >>= 1;
            a = ((p->field_38 < 0x20 ? p->field_38 + 3 : p->field_38) >> 2) + p->field_16;
            a -= p->field_26;
            a -= p->field_16;
            if (abs(a) < 8) {
                p->field_24 = 0;
                p->field_26 = 0;
                p->field_28 = 0;
                return;
            }
        }
        fn_42e740(g_00a37c66, 0x2666, 3, (int)p);
        p->field_40++;
    } else if (p->field_00 == 9) {
        ret = fn_450b20(p);
        if (ret != 0) {
            fn_418ae0((ret << 16) + 0x100, (p->field_16 << 16) + 0x100, (p->field_14 << 16) + p->field_18);
        }
    }
}
