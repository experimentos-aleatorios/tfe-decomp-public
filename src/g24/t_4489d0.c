/*
 * probes/r_4489d0/READABLE.c -- Clean C reconstruction of 0x004489d0 (92 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004489d0..0x00448a30 (TU 24, 96 B span including 4 NOPs).
 * - Semantics: Iterates a 432-entry pointer table at 0x00a312e4. For each non-null
 *   entry with flag 0x40 set at +0x24, and valid chained pointers (*entry)->+8->+4,
 *   calls fn_448920(entry, g_004c6538). Unless the object type byte (+0x0c) is 3
 *   or 0x21, copies word at entry+0x14 to (*entry)->+0x2a.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Inner {
    char pad0[4];
    void *field4;
} Inner;

typedef struct Obj {
    struct Obj *pad0;
    char pad4[4];
    Inner *field8;
    unsigned char type;
    char padD[0x2a - 0x0d];
    unsigned short field2a;
} Obj;

typedef struct Entry {
    Obj *obj;
    char pad4[0x14 - 0x04];
    unsigned short field14;
    char pad16[0x24 - 0x16];
    unsigned char flags;
} Entry;

extern void __fastcall fn_448920(Entry *entry, void *arg);

extern void *g_004c6538;
extern Entry *g_00a312e4[432];

void __fastcall t_4489d0(void)
{
    void *ebx;
    int i;

    ebx = g_004c6538;
    for (i = 0; i < 432; i++) {
        Entry *esi = g_00a312e4[i];
        Obj *edi;
        Inner *eax;

        if (esi == 0)
            continue;
        if ((esi->flags & 0x40) == 0)
            continue;
        edi = esi->obj;
        if (edi == 0)
            continue;
        eax = edi->field8;
        if (eax == 0)
            continue;
        if (eax->field4 == 0)
            continue;

        fn_448920(esi, ebx);

        if (edi->type == 3)
            continue;
        if (edi->type == 0x21)
            continue;
        edi->field2a = esi->field14;
    }
}
