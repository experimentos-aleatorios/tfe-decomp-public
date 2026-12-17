/*
 * probes/r_4025a0/READABLE.c -- Clean C reconstruction of 0x004025a0 (122 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004025a0..0x0040261a (TU 0, GAME region); one direct caller.
 * - Semantics: Guarded lookup of a 16-bit code from a bank entry; resolves it through
 *   fn_4066d0, then tracks the resulting object in g_004c6350. Returns 1 when a fresh
 *   object is installed (after notifying fn_402530), 0 when it is unchanged or on the
 *   failure path (which clears g_004c6350).
 * - Globals/structs: g_004c6354 is the enable flag, g_004c6334 selects the bank
 *   (only 0x10/0x11 valid), g_004c6338 indexes the 28-byte entries, g_004ae370 holds
 *   16-byte bank slots, g_004c6350 caches the current object.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct BankEntry {
    unsigned char reserved[14];
    unsigned short code;
    unsigned char tail[12];
} BankEntry; /* sizeof == 28 */

typedef struct BankSlot {
    BankEntry *entries;
    unsigned char reserved[12];
} BankSlot; /* sizeof == 16 */

extern int g_004c6354;
extern int g_004c6334;
extern int g_004c6338;
extern int g_004c6350;
extern BankSlot g_004ae370[];

extern void * __fastcall fn_4066d0(int code);
extern void __fastcall fn_402530(int arg, void *object);

int __fastcall t_4025a0(void)
{
    int bank, index;
    unsigned short code;
    void *object;

    if (g_004c6354 != 0) {
        bank = g_004c6334;
        if (bank == 0x10 || bank == 0x11) {
            index = g_004c6338;
            code = g_004ae370[bank].entries[index].code;
            object = fn_4066d0(code);
            if (object != 0) {
                if (g_004c6350 != (int)object) {
                    fn_402530(1, object);
                    g_004c6350 = (int)object;
                    return 1;
                }
                g_004c6350 = (int)object;
                return 0;
            }
        }
    }

    g_004c6350 = 0;
    return 0;
}
