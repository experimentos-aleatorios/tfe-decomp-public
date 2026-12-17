/*
 * probes/r_44df00/READABLE.c -- Clean C reconstruction of 0x0044df00
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044df00..0x0044df70 (102 B code / 112 B span, TU 25, GAME).
 * - Semantics: Iterates `info->count` entries. For each, calls fn_458780(arg3, ptr, entry)
 *   to transform the entry, then adds arg3 field_14/18/1C >> 2 into entry field_00/04/08,
 *   copies a short from ptr+6 into entry->field_0C, advances ptr by 8 and entry by 0x10.
 * - Caller: 1 direct caller. Callee: fn_458780 (0x00458780), __fastcall.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct SrcEntry {
    int field_00;
    int field_04;
    int field_08;
    short field_0C;
    short pad_0E;
} SrcEntry; /* sizeof 0x10 */

typedef struct Info {
    unsigned char pad0[6];
    unsigned char count;
    unsigned char pad7[9];
    unsigned char *ptr10;
} Info; /* count at 0x06, ptr10 at 0x10 */

typedef struct Obj {
    unsigned char pad0[0x14];
    int field_14;
    int field_18;
    int field_1C;
    unsigned char pad20[0x18];
    Info *info;        /* 0x38 */
    SrcEntry *entries; /* 0x3C */
} Obj;

typedef struct Arg3 {
    unsigned char pad0[0x14];
    int field_14;
    int field_18;
    int field_1C;
} Arg3;

extern void __fastcall fn_458780(Arg3 *arg, unsigned char *ptr, SrcEntry *entry);

void __fastcall t_44df00(void *unused, Obj *obj, Arg3 *arg3)
{
    Info *info;
    unsigned char *ptr;
    int count;
    SrcEntry *entry;

    info = obj->info;
    count = (int)info->count;
    ptr = info->ptr10;
    entry = obj->entries;

    if (count > 0) {
        int i;
        for (i = count; i > 0; i--) {
            fn_458780(arg3, ptr, entry);
            entry->field_00 += arg3->field_14 >> 2;
            entry->field_04 += arg3->field_18 >> 2;
            entry->field_08 += arg3->field_1C >> 2;
            entry->field_0C = *(short *)(ptr + 6);
            ptr += 8;
            entry++;
        }
    }
}
