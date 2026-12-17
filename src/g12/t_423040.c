/*
 * src/g12/t_423040.c -- Clean C reconstruction of 0x00423040 (160 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00423040..0x004230e0 (TU 12, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 160/160 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

/*
 * cand.c for 0x00423040
 */
typedef struct Src {
    short f0;
    short f2;
    short f4;
    short f6;
} Src;

typedef struct GObj {
    int field0;
    void *field4;
} GObj;

typedef struct Dst {
    short field0;
    short pad2;
    short field4;
    short field6;
    int pad8;
    int padc;
    GObj *field10;
    short field14;
    short field16;
    short field18;
    short field1a;
    char pad1c[26];
    short field36;
    short field38;
    short pad3a;
    short field3c;
    int field40;
    int field44;
} Dst;

extern GObj *g_00a319f8;
extern short __fastcall fn_44f5c0(void *p, int q);

void __fastcall t_423040(Src *a, Dst *b, int c)
{
    b->field10 = g_00a319f8;
    if (g_00a319f8) {
        b->field0 = 4;
        b->field14 = a->f0;
        b->field16 = a->f2;
        b->field18 = a->f4;
        b->field1a = a->f6;
        b->field38 = a->f6;
        b->field44 = c;
        b->field4 = (short)(a->f6 * 3);
        {
            int q = a->f6 / 5;
            b->field3c = 0;
            b->field40 = 0;
            b->field38 = 0;
            b->field6 = (short)q;
            b->field36 = fn_44f5c0(b->field10->field4, q);
        }
    }
}
