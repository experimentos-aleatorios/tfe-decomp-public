/*
 * probes/r_4731b0/READABLE.c -- clean C reconstruction of PC.EXE 0x004731b0
 *
 * PORT NOTES:
 * - __fastcall inputs: ecx=source byte pointer, edx=bit-pack layout, stack arg=cache tag.
 * - Builds 256 32-bit LUT entries at 0x00a81dc0 from 3-byte source records.
 * - Caches the last (source pointer, tag) pair in globals 0x007a121c/0x007a1224;
 *   a matching pair returns immediately. A null source uses default data at 0x00a8616c.
 * - Leaf function, no calls or imports. Compiler: MSVC 5.0 SP3 (/nologo /Gr /O2 /c).
 * - Verified byte-identical code: 288-byte span, differing=0; PLANT OK.
 */

typedef struct S_4731b0 {
    int pad00;     /* +0x00 */
    int field_04;  /* +0x04 */
    int field_08;  /* +0x08 */
    int pad0c;
    int field_10;  /* +0x10 */
    int field_14;  /* +0x14 */
    int pad18;
    int field_1c;  /* +0x1c */
    int field_20;  /* +0x20 */
    int pad24;
    int field_28;  /* +0x28 */
    int field_2c;  /* +0x2c */
    int field_30;  /* +0x30 */
} S_4731b0;

extern unsigned char g_00a8616c[];
extern unsigned int g_00a81dc0[256];
extern unsigned char *g_007a121c;
extern int g_007a1224;

void __fastcall t_4731b0(unsigned char *arg0, S_4731b0 *arg1, int arg2)
{
    unsigned char *p;
    unsigned int *out;
    unsigned int *end;

    if (arg0 == 0) {
        arg0 = g_00a8616c;
    }

    if (g_007a121c == arg0) {
        int tmp = g_007a1224;
        if (tmp == arg2) {
            return;
        }
    }

    out = g_00a81dc0;
    end = g_00a81dc0 + 256;
    p = arg0 + 2;

    do {
        int shift;
        unsigned int b;
        unsigned int s;
        unsigned int v;
        unsigned int a;

        shift = 6 - arg1->field_08;
        b = (unsigned int)p[-2];
        if (shift > 0) {
            b >>= shift;
        } else {
            b <<= -shift;
        }
        b <<= arg1->field_04;

        shift = 6 - arg1->field_20;
        s = (unsigned int)p[-1];
        if (shift > 0) {
            s >>= shift;
        } else {
            s <<= -shift;
        }
        s <<= arg1->field_1c;

        shift = 6 - arg1->field_14;
        v = (unsigned int)p[0];
        if (shift > 0) {
            v >>= shift;
        } else {
            v <<= -shift;
        }
        v <<= arg1->field_10;

        if (arg1->field_30 != 0) {
            shift = arg1->field_2c - 8;
            if (shift > 0) {
                a = 0xffu;
                a = (unsigned int)((int)a >> shift);
                a <<= arg1->field_28;
            } else {
                a = 0xffu;
                a <<= -shift;
                a <<= arg1->field_28;
            }
        } else {
            a = 0;
        }

        *out = a | v | s | b;
        out++;
        p += 3;
    } while ((int)out < (int)end);

    g_007a121c = arg0;
    g_007a1224 = arg2;
}
