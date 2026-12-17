/*
 * probes/r_474f30/cand.c -- Clean C reconstruction of 0x00474f30
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00474f30..0x00474fa0 (TU 31, 106 B code / 112 B span).
 * - Semantics: if g_007a1238==0 return 0; walk g_00a81da0 nodes starting at
 *   g_00a81da4 freeing each via LocalFree (IAT 0x004aa09c), free g_00a81db0/
 *   g_00a81db8/g_00a81dbc if non-null, clear g_007a1238.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef void *(__stdcall *PFN_LocalFree)(void *);

extern int g_007a1238;
extern unsigned int g_00a81da0;
extern void **g_00a81da4;
extern void *g_00a81db0;
extern void *g_00a81db8;
extern void *g_00a81dbc;
extern PFN_LocalFree g_004aa09c;

int __fastcall t_474f30(void)
{
    unsigned int count;
    void **p;
    unsigned int i;
    PFN_LocalFree pfn;

    if (!g_007a1238)
        return 0;

    count = g_00a81da0;
    p = g_00a81da4;
    i = 0;
    pfn = g_004aa09c;
    if (count > 0) {
        do {
            void **next = (void **)*p;
            pfn(p);
            i++;
            p = next;
        } while (i < g_00a81da0);
    }

    if (g_00a81db0)
        pfn(g_00a81db0);
    if (g_00a81db8)
        pfn(g_00a81db8);
    {
        void *v = g_00a81dbc;
        if (v)
            v = pfn(v);
        g_007a1238 = 0;
        return (int)v;
    }
}
