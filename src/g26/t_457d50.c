/*
 * probes/r_457d50/READABLE.c -- Clean C reconstruction of 0x00457d50 (132 B code / 144 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00457d50..0x00457de0 (TU 26, GAME).
 * - Semantics: One-shot initializer guarded by g_005349e8. If already set,
 *   returns 1. Otherwise sets g_005349e8=1, iterates g_005349ec entries in
 *   array g_005105b0 (stride 0x114). For each entry, probes base+0x80 (field b)
 *   then base+0x00 (field a) via fn_45af10; on success calls fn_46b290(buf,4),
 *   stores result to entry offset 0x100, increments g_005349f4, then advances.
 *   Returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0, CLEAN), verify.py --plant PLANT OK.
 */

typedef struct Entry {
    unsigned char a[0x80];      /* 0x000 */
    unsigned char b[0x80];      /* 0x080 */
    int c;                      /* 0x100 */
    unsigned char pad[0x10];    /* 0x104 */
} Entry; /* sizeof == 0x114 */

extern int g_005349e8;
extern int g_005349ec;
extern int g_005349f4;
extern Entry g_005105b0[];

extern int __fastcall fn_45af10(void *p);
extern int __fastcall fn_46b290(void *p, int arg);

int __fastcall t_457d50(void)
{
    int i;

    if (g_005349e8)
        return 1;

    g_005349e8 = 1;
    i = 0;
    if (g_005349ec > 0) {
        unsigned char *p = (unsigned char *)g_005105b0 + 0x80;
        do {
            unsigned char *a = p - 0x80;
            if (fn_45af10(a)) {
                *(int *)(p + 0x80) = fn_46b290(a, 4);
                g_005349f4++;
            } else if (fn_45af10(p)) {
                *(int *)(p + 0x80) = fn_46b290(p, 4);
                g_005349f4++;
            }
            i++;
            p += 0x114;
        } while (i < g_005349ec);
    }

    return 1;
}
