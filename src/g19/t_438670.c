#include <stddef.h>
#include <stdlib.h>

/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00438670..0x0043878f (281 B code / 288 B span, TU 19, GAME).
 * - Semantics: Iterates 62 slots at g_00a31f90+0x2C (stride 0x1C). For each
 *   slot with a valid target, updates target field_08 based on slot flags/params
 *   (mode 0x800 uses fn_40cff0+abs threshold, mode 0x8 decrements, else
 *   increments, clamping/toggling flag 0x8 at bounds; flag 0x4 clear uses
 *   0x2000 to select 0 or slot[0x19]). Stores (ecx - slot[0x19]) to target[0].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned char *g_00a31f90;
extern int __fastcall fn_40cff0(int);

typedef struct SlotTarget {
    int field_00;
    int pad_04;
    short field_08;
} SlotTarget;

typedef struct Slot {
    short flags;                /* +0x00 */
    char pad_02[0x12];
    SlotTarget *target;         /* +0x14 */
    unsigned char field_18;     /* +0x18 */
    unsigned char field_19;     /* +0x19 */
    unsigned char field_1A;     /* +0x1A */
    char pad_1B;
} Slot;

void __fastcall t_438670(void)
{
    unsigned char *base;
    Slot *s;
    int i;

    base = g_00a31f90;
    if (base == 0)
        return;

    s = (Slot *)(base + 0x2C);
    i = 0x3E;
    do {
        SlotTarget *t;

        t = s->target;
        if (t != 0) {
            short flags;
            int ecx;

            flags = s->flags;
            if (flags & 4) {
                {
                    short cx;
                    cx = flags & 0x800;
                    if (cx != 0) {
                        short bx;
                        int scaled;

                        scaled = ((short)fn_40cff0((int)t->field_08) * (int)(unsigned char)s->field_19) >> 14;
                        bx = t->field_08;
                        ecx = scaled;
                        if (abs((int)bx) > 0x8000) {
                            t->field_08 = (short)(bx + (s->field_1A << 4));
                        } else {
                            t->field_08 = (short)(bx + (s->field_18 << 4));
                        }
                        goto done_flags;
                    }
                }
                if (flags & 8) {
                    short v;
                    int vshift;

                    t->field_08 = (short)(t->field_08 - s->field_1A);
                    v = t->field_08;
                    ecx = (int)v >> 4;
                    vshift = ecx;
                    if (abs(vshift) >= (int)(unsigned char)s->field_19) {
                        int n;
                        n = -(int)(unsigned char)s->field_19;
                        ecx = n;
                        t->field_08 = (short)(n << 4);
                        s->flags ^= 8;
                    }
                } else {
                    t->field_08 = (short)(t->field_08 + s->field_18);
                    ecx = (int)t->field_08 >> 4;
                    if (ecx >= (int)(unsigned char)s->field_19) {
                        ecx = (int)(unsigned char)s->field_19;
                        t->field_08 = (short)(ecx << 4);
                        s->flags ^= 8;
                    }
                }
            } else {
                if (flags & 0x2000) {
                    ecx = 0;
                } else {
                    ecx = (unsigned char)s->field_19;
                }
            }
done_flags:
            t->field_00 = ecx - (int)(unsigned char)s->field_19;
        }
        s++;
        i--;
    } while (i != 0);
}
