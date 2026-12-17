/*
 * probes/r_44be40/READABLE.c -- Clean C reconstruction of 0x0044be40
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044be40..0x0044bed0 (133 B code / 144 B span, TU 24).
 * - Semantics: Iterates three collections of objects, calling fn_44bc20 on
 *   selected entries. First loop: all entries in g_00a36578[0..g_00a36574).
 *   Second loop: entries in g_00a2d660[0..g_004c651c) whose flags at +0x24c
 *   lack 0x20 and 0x21000000, and +0x250 lacks 0x2000. Third: single object
 *   g_004c6560 if non-null and flag 0x20 at +0x24c is clear.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj44bc20 {
    unsigned char pad0[0x24c];
    unsigned int flags24c;
    unsigned int flags250;
} Obj44bc20;

extern int g_00a36574;
extern Obj44bc20 *g_00a36578[];
extern int g_004c651c;
extern Obj44bc20 *g_00a2d660[];
extern Obj44bc20 *g_004c6560;

extern void __fastcall fn_44bc20(Obj44bc20 *obj);

void __fastcall t_44be40(void)
{
    int i;
    int count;
    Obj44bc20 **p;
    Obj44bc20 *obj;

    count = g_00a36574;
    i = 0;
    if (count > 0) {
        p = g_00a36578;
        do {
            fn_44bc20(*p);
            count = g_00a36574;
            i++;
            p++;
        } while (i < count);
    }

    count = g_004c651c;
    i = 0;
    if (count > 0) {
        p = g_00a2d660;
        do {
            obj = *p;
            if (!(obj->flags24c & 0x20) &&
                !(obj->flags24c & 0x21000000) &&
                !(obj->flags250 & 0x2000)) {
                fn_44bc20(obj);
            }
            count = g_004c651c;
            i++;
            p++;
        } while (i < count);
    }

    obj = g_004c6560;
    if (obj != 0 && !(obj->flags24c & 0x20)) {
        fn_44bc20(obj);
    }
}
