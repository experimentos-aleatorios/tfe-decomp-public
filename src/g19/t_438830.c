/*
 * probes/r_438830/cand.c -- Clean C reconstruction of 0x00438830 (119 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00438830 (TU 19, GAME)
 * - Semantics: Checks a flag on the current entity's type entry; if not set,
 *   manages a countdown timer (g_00a36688) toggled by g_00a36690, reloading
 *   it via fn_418d80() % 300 or % 10.
 * - Globals: g_004c6560 (entity ptr), g_00a2fa00 (flag table ptr),
 *   g_00a36688/g_00a36690 (counters).
 * - Callees: fn_438820(), fn_418d80().
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Entity438830 {
    char pad0[0x2bc];
    short field_2bc;
} Entity438830;

extern Entity438830 *g_004c6560;
extern unsigned int *g_00a2fa00;
extern int g_00a36688;
extern int g_00a36690;
extern void __fastcall fn_438820(void);
extern int __fastcall fn_418d80(void);

void __fastcall t_438830(void)
{
    Entity438830 *e;
    int idx;
    unsigned int *flags;

    e = g_004c6560;
    if (e != 0) {
        idx = e->field_2bc;
        flags = g_00a2fa00;
        if (flags[idx * 9] & 0x202000)
            return;
    }

    if (g_00a36688 != 0)
        goto decrement;

    fn_438820();
    if (g_00a36688 != 0)
        goto decrement;

    goto reload;

decrement:
    g_00a36688--;
    return;

reload:
    g_00a36690++;
    if (g_00a36690 & 1) {
        g_00a36688 = fn_418d80() % 300;
    } else {
        g_00a36688 = fn_418d80() % 10;
    }
}
