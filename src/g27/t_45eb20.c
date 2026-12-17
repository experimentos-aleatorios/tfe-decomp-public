/*
 * probes/r_45eb20/cand.c -- Clean C reconstruction of 0x0045eb20 (72 B / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045eb20..0x0045eb68 (TU 27, 72 B code + 8 B align = 80 B).
 * - Semantics: LSI_FindHeap - searches a 200-entry heap table for the entry whose
 *   [base, limit] range contains `ptr` (in ECX). Returns the entry base pointer on
 *   match, or 0 on miss. If g_00546b44 is set, returns 0 immediately. On full scan
 *   miss (200 entries checked), logs error via fn_45b2b0(0xc, string).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00546b44;
extern int __cdecl fn_45b2b0(int a1, int a2);
extern char g_004b6b4c[];

typedef struct HeapEntry {
    char pad0[8];
    unsigned int base;   /* +0x08 */
    unsigned int limit;  /* +0x0c */
    char pad10[16];      /* 0x20 total */
} HeapEntry; /* sizeof == 0x20 */

extern HeapEntry g_00a84700[200];

void *__fastcall t_45eb20(void *ptr)
{
    int i;
    unsigned int *p;

    if (g_00546b44)
        return 0;

    i = 0;
    p = &g_00a84700[0].limit;
    do {
        unsigned int base = *(p - 1);
        void *entry = (void *)(p - 3);
        if ((unsigned int)ptr >= base && (unsigned int)ptr <= *p)
            return entry;
        p += 8;
        i++;
    } while ((int)p < (int)&g_00a84700[200].limit);

    if (i == 200)
        fn_45b2b0(0xc, (int)g_004b6b4c);
    return 0;
}
