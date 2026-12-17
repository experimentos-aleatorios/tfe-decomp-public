/*
 * probes/r_434e30/READABLE.c -- Clean C reconstruction of 0x00434e30 (195 B code / 208 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00434e30..0x00434f00 (TU 18, GAME).
 * - Semantics: Using base pointer g_00a31f90, runs two loops over obj->field_248
 *   and obj->field_2BC:
 *   1) 16 iterations (i = 0..15): calls fn_434b10(..., base+0x6F4+i, base+0x704+i*0x20);
 *      when nonzero, plays sound fn_42e740(g_00a37cbc, 0x2666, 2, 0) if g_00a366b0 != i+1,
 *      then records g_00a366b0 = i+1 and g_00a366b4 = g_00a2da50.
 *   2) 8 iterations (i = 0..7): calls fn_434c00(..., base+0x924+i, base+0x92C+i*0x20);
 *      when nonzero, plays fn_42e740(g_00a37cbe, 0x2666, 2, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (208/208 B span, differing=0, relocs=11),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Obj434e30 {
    char pad0[0x248];
    void *field_248;
    char pad24C[0x2BC - 0x24C];
    short field_2BC;
} Obj434e30;

extern char *g_00a31f90;
extern int g_00a366b0;
extern int g_00a366b4;
extern int g_00a2da50;
extern short g_00a37cbc;
extern short g_00a37cbe;

extern int __fastcall fn_434b10(void *a, int b, char *c, char *d);
extern int __fastcall fn_434c00(void *a, int b, char *c, char *d);
extern void __fastcall fn_42e740(int a, int b, int c, int d);

void __fastcall t_434e30(Obj434e30 *obj)
{
    char *base;
    int i;

    base = g_00a31f90;
    for (i = 0; i < 16; i++) {
        if (fn_434b10(obj->field_248, (int)obj->field_2BC, base + 0x6F4 + i, base + 0x704 + i * 0x20)) {
            if (g_00a366b0 != i + 1) {
                fn_42e740((int)g_00a37cbc, 0x2666, 2, 0);
            }
            g_00a366b0 = i + 1;
            g_00a366b4 = g_00a2da50;
        }
    }

    for (i = 0; i < 8; i++) {
        if (fn_434c00(obj->field_248, (int)obj->field_2BC, base + 0x924 + i, base + 0x92C + i * 0x20)) {
            fn_42e740((int)g_00a37cbe, 0x2666, 2, 0);
        }
    }
}
