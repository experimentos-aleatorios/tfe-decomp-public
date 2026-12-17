/*
 * probes/r_468fc0/cand.c -- Clean C reconstruction of 0x00468fc0 (116 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00468fc0..0x00469040 (TU 28, GAME).
 * - Semantics: t_468fc0 queries a resource via fn_468e50; if valid and type==16
 *   and there are fewer than 16 entries, records {field_04, field_08, field_1c}
 *   into the table at g_0069e2b0 and increments its count (at +0xC0).
 *   t_469010 returns cached init flag g_006aebf8, or calls fn_47b5c0 to init it.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */

typedef struct Rec468fc0 {
    int field_00;
    int field_04;
    int field_08;
    unsigned char pad0c[0x10];
    int field_1c;
} Rec468fc0;

typedef struct SlotEntry {
    int field_00;
    int field_04;
    int field_08;
} SlotEntry; /* sizeof == 0x0C */

typedef struct SlotTable {
    SlotEntry entries[16];
    int count;
} SlotTable; /* sizeof == 0xC4 */

extern SlotTable g_0069e2b0;
extern int g_006aebf8;

extern int __fastcall fn_468e50(int a, int b);
extern int __fastcall fn_47b5c0(void);

void __fastcall t_468fc0(Rec468fc0 *this)
{
    int index;

    if (fn_468e50(this->field_04, this->field_08) == 0)
        return;
    if (this->field_1c != 16)
        return;

    index = g_0069e2b0.count;
    if (index >= 16)
        return;

    g_0069e2b0.entries[index].field_00 = this->field_04;
    g_0069e2b0.entries[index].field_04 = this->field_08;
    g_0069e2b0.entries[index].field_08 = this->field_1c;
    g_0069e2b0.count = g_0069e2b0.count + 1;
}

int __fastcall t_469010(void)
{
    if (g_006aebf8 != 0)
        return 1;
    if (fn_47b5c0() == 0)
        return 0;
    g_006aebf8 = 1;
    return 1;
}
