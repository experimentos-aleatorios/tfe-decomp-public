/*
 * probes/r_45e9f0/READABLE.c -- Clean C reconstruction of 0x0045e9f0 (86 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045e9f0 (TU 27, GAME).
 * - Semantics: Clears g_00a86724, then if g_00546b44 is set returns 1.
 *   Otherwise calls fn_476cc0(), zeroes the 0x640-dword buffer at g_00a84700,
 *   calls fn_45e8c0(arg) storing result in g_004b6ae0; on success sets
 *   result->field_4 to 0 and returns 1, else returns 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj45e9f0 {
    char pad0[4];
    int field_4;
} Obj45e9f0;

extern int g_00546b44;
extern int g_00a86724;
extern int g_00a84700[0x640];
extern Obj45e9f0 *g_004b6ae0;

extern void __fastcall fn_476cc0(void);
extern Obj45e9f0 *__fastcall fn_45e8c0(void *arg);

int __fastcall t_45e9f0(void *arg)
{
    Obj45e9f0 *obj;
    int i;

    g_00a86724 = 0;
    if (g_00546b44 != 0) {
        return 1;
    }

    fn_476cc0();

    for (i = 0; i < 0x640; i++) {
        g_00a84700[i] = 0;
    }

    obj = fn_45e8c0(arg);
    g_004b6ae0 = obj;
    if (obj != 0) {
        obj->field_4 = 0;
        return 1;
    }

    return 0;
}
