/*
 * src/g11/t_415b20.c -- Clean C reconstruction of 0x00415b20 (96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00415b20..0x00415b80 (TU 11, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj {
    int f0;
    int f4;
    unsigned char pad08[0x1c];
    int flags24;
    unsigned char pad28[4];
    unsigned char flags2c;
    unsigned char count2d;
    unsigned char pad2e[4];
    unsigned short ids[1];
} Obj;

extern Obj *g_00a312e4[432];

Obj * __fastcall t_415b20(int search, int mask)
{
    Obj **p;
    for (p = g_00a312e4; (int)p < (int)(g_00a312e4 + 432); p++) {
        Obj *o = *p;
        if (!o) continue;
        if (!o->f4) continue;
        if (!(mask & o->flags24)) continue;
        if (!(o->flags2c & 1)) continue;
        {
            int i;
            for (i = 0; i < o->count2d; i++) {
                if (o->ids[i] == search) return o;
            }
        }
    }
    return 0;
}
