/*
 * src/g81/t_47ecd0.c -- Clean C reconstruction of 0x0047ecd0 (92 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047ecd0..0x0047ed30 (TU 81, GAME), __fastcall(obj, idx, flag).
 * - Semantics: Validates buffer entry via fn_47ebe0; optionally calls fn_47e3f0;
 *   always calls fn_47e410; returns 1 on success, 0 on failure.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct BufEntry {
    int field_00;
    int offset;
    unsigned int size;
    int active;
} BufEntry;

typedef struct BufArena {
    int field_00;
    unsigned int base;
    unsigned int end;
    unsigned int count;
    unsigned int pad_10;
    unsigned int cursor;
    BufEntry *entries;
} BufArena;

extern int __fastcall fn_47ebe0(BufArena *arena, unsigned int index);
extern void __stdcall fn_47e3f0(int a, unsigned int b, unsigned int c, int d);
extern void __stdcall fn_47e410(int a, unsigned int b, unsigned int c, int d);

int __fastcall t_47ecd0(BufArena *obj, unsigned int idx, int flag)
{
    if (!fn_47ebe0(obj, idx))
        return 0;

    if (flag) {
        fn_47e3f0(obj->field_00, obj->entries[idx].offset, 3, obj->entries[idx].field_00);
    }

    fn_47e410(obj->field_00, obj->entries[idx].offset, 3, obj->entries[idx].field_00);
    return 1;
}
