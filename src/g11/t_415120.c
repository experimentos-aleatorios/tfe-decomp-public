/*
 * probes/r_415120/cand.c -- Clean C reconstruction of 0x00415120
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00415120..0x0041516b (75 B code / 80 B span, TU 11).
 * - Semantics: Iterates count bytes at +0x2d over u16 array at +0x32; for each
 *   element calls fn_434de0(g_004c6560, flag?5:0, value) where flag is bit 0x20
 *   at +0x24.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_004c6560;
extern void __fastcall fn_434de0(void *obj, void *a2, void *a3);

typedef struct Obj415120 {
    unsigned char pad0[0x24];
    unsigned char flags24;
    unsigned char pad25[8];
    unsigned char count2d;
    unsigned char pad2e[4];
    unsigned short arr32[1];
} Obj415120;

void __fastcall t_415120(Obj415120 *obj)
{
    int i;
    unsigned short *p;

    i = 0;
    if ((unsigned char)obj->count2d <= 0)
        return;

    p = obj->arr32;
    do {
        if (obj->flags24 & 0x20)
            fn_434de0((void *)g_004c6560, (void *)5, (void *)(unsigned int)*p);
        else
            fn_434de0((void *)g_004c6560, (void *)0, (void *)(unsigned int)*p);
        i++;
        p++;
    } while (i < (int)(unsigned char)obj->count2d);
}
