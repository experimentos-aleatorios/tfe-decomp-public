/*
 * probes/r_402530/cand.c -- Clean C reconstruction of 0x00402530
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00402530..0x0040259b (107 B code, 112 B span incl. padding)
 * - TU 0 (GAME), __fastcall, 2 direct callers.
 * - Semantics: Operates on current bank slot (g_004c6334 index into g_004ae370)
 *   when slot is 0x10 or 0x11. For a==0, advances g_004c6338+1 into g_004c6354
 *   and sets g_004c6350=0xD. For a==1, looks up a u16 field from the bank entry
 *   at index g_004c6338*7 and passes it to fn_406690(b, val), then clears
 *   g_004c6354 and calls fn_406710.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct BankEntry {
    unsigned char pad0[0x0e];
    unsigned short field_e;
    unsigned char pad10[0x0c];
} BankEntry; /* sizeof == 0x1c */

typedef struct BankSlot {
    BankEntry *entries;
    unsigned char reserved[12];
} BankSlot; /* sizeof == 0x10 */

extern BankSlot g_004ae370[];
extern int g_004c6334;
extern int g_004c6338;
extern int g_004c6350;
extern int g_004c6354;

extern void __fastcall fn_406690(int a, int b);
extern void __fastcall fn_406710(void);

void __fastcall t_402530(int a, int b)
{
    BankSlot *slot;
    int idx;
    int cur;

    idx = g_004c6334;
    slot = &g_004ae370[idx];
    if (idx != 0x10 && idx != 0x11) {
        return;
    }

    cur = g_004c6338;
    if (a == 0) {
        g_004c6350 = 0xd;
        g_004c6354 = cur + 1;
    }
    if (a == 1) {
        unsigned short val;

        val = *(unsigned short *)((unsigned char *)slot->entries + cur * 28 + 0x0e);
        fn_406690(b, (int)val);
        g_004c6354 = 0;
        fn_406710();
    }
}
