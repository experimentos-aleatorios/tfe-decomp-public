/*
 * probes/r_441f60/READABLE.c -- Clean C reconstruction of 0x00441f60 (107 B / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00441f60..0x00441fd0 (TU 23).
 * - Semantics: Dispatches on g_004c64a8 (must be 0x24 or 0x25) and arg1.
 *   arg1==0: sets g_004c64b0=13, g_004c64b4 = byte_at_entry[7]+1.
 *   arg1==1: reads word from indexed sub-element, calls fn_406690(arg2, word),
 *            clears g_004c64b4, calls fn_406710().
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct SubEntry {
    char pad[0xe];
    unsigned short field_e;
    char pad2[0x1c - 0x10];
} SubEntry; /* sizeof == 0x1c */

typedef struct Entry {
    SubEntry *sub;
    char pad[3];
    unsigned char field_7;
    char pad2[8];
} Entry; /* sizeof == 0x10 */

extern Entry g_004b5728[];
extern int g_004c64a8;
extern int g_004c64b0;
extern int g_004c64b4;

extern void __fastcall fn_406690(int a, int b);
extern void __fastcall fn_406710(void);

void __fastcall t_441f60(int arg1, int arg2)
{
    Entry *e;
    int idx;

    idx = g_004c64a8;
    e = (Entry *)((char *)g_004b5728 + (idx << 4));
    if (idx == 0x24 || idx == 0x25) {
        if (arg1 == 0) {
            int v = (int)e->field_7;
            g_004c64b0 = 13;
            g_004c64b4 = v + 1;
        }
        if (arg1 == 1) {
            unsigned char f7 = e->field_7;
            SubEntry *sub = e->sub;
            int v = (int)sub[f7].field_e;
            fn_406690(arg2, v);
            g_004c64b4 = 0;
            fn_406710();
        }
    }
}
