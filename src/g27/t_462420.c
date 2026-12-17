/*
 * probes/r_462420/READABLE.c -- Clean C reconstruction of 0x00462420 (142 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00462420..0x004624ae (TU 27, 142 B code / 144 B span).
 * - Semantics: Finds a cache slot index. Reads priority mode at +0x10:
 *   0 = first-fit free slot; 1 or 2 = best-fit (lowest +0x08) among free slots;
 *   other values trigger an error via fn_45b2b0(0, "Priorite de cache incorrecte").
 *   Scans 2000 entries of stride 0x1c starting at +0x18. A slot is free when
 *   field_0c == 0, field_00 != 0, field_10 == 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __cdecl fn_45b2b0(int a, const char *msg);
extern const char g_004b6ea4[];

typedef struct CacheEntry {
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
} CacheEntry; /* sizeof == 0x1c */

typedef struct Cache {
    char pad_00[0x10];
    int mode;
    int pad_14;
    CacheEntry entries[2000];
} Cache;

int __fastcall t_462420(Cache *self, int edx_unused, int stack_unused)
{
    int mode;
    int result;
    int best;
    int i;
    CacheEntry *e;

    (void)edx_unused;
    (void)stack_unused;

    mode = self->mode;
    result = -1;
    best = 0x7fffffff;

    if (mode != 0) {
        if (mode > 0 && mode <= 2) {
            i = 0;
            e = self->entries;
            while (i < 2000) {
                if (e->field_0c == 0 && e->field_00 != 0 && e->field_10 == 0) {
                    if (e->field_08 < best) {
                        best = e->field_08;
                        result = i;
                    }
                }
                i++;
                e++;
            }
            return result;
        }
        fn_45b2b0(0, g_004b6ea4);
        return -1;
    }

    i = 0;
    e = self->entries;
    while (i < 2000) {
        if (e->field_0c == 0 && e->field_00 != 0 && e->field_10 == 0) {
            return i;
        }
        i++;
        e++;
    }
    return -1;
}
