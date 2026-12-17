/*
 * probes/r_436530/READABLE.c -- Clean C reconstruction of 0x00436530 (92 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00436530..0x0043658c (TU 18, 92 B code / 96 B span).
 * - Semantics: Two cleanup passes. First iterates pointer table [0x00a30b5c, 0x00a30c00)
 *   (41 entries) and calls fn_410d20 on each non-null entry. Second iterates
 *   [0x00a312e4, 0x00a319a4) (432 entries); for entries with flag 0x40 set at +0x24
 *   and a valid obj->field8->field4 chain, calls fn_410e50(entry, g_004c6538).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: PASS (built=96, target=92/96, differing=0), lawcheck CLEAN, PLANT OK.
 */

typedef struct ObjC {
    char pad0[4];
    void *field4;
} ObjC;

typedef struct ObjA {
    char pad0[8];
    ObjC *field8;
} ObjA;

typedef struct Entry {
    ObjA *obj;
    char pad4[0x20];
    unsigned char flags;
} Entry;

extern void *g_00a30b5c[41];
extern Entry *g_00a312e4[432];
extern void *g_004c6538;

extern void __fastcall fn_410d20(void *p);
extern void __fastcall fn_410e50(Entry *e, void *arg);

void __fastcall t_436530(void)
{
    void **p;
    Entry **q;

    for (p = g_00a30b5c; (int)p < (int)(g_00a30b5c + 41); p++) {
        if (*p != 0) {
            fn_410d20(*p);
        }
    }

    for (q = g_00a312e4; (int)q < (int)(g_00a312e4 + 432); q++) {
        Entry *e = *q;
        if (e != 0 && (e->flags & 0x40) != 0) {
            ObjA *a = e->obj;
            if (a != 0) {
                ObjC *c = a->field8;
                if (c != 0 && c->field4 != 0) {
                    fn_410e50(e, g_004c6538);
                }
            }
        }
    }
}
