/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00403b90 (90 B code / 96 B span)
 * - Selects bank entry index for g_004c6334 slot into g_004c6338.
 * - __fastcall/void, no args. MSVC 5.0 SP3 /nologo /Gr /O2 /c.
 */

typedef struct BankEntry {
    unsigned char pad0[4];
    unsigned char flags;
    unsigned char pad1[0x17];
} BankEntry;

typedef struct BankSlot {
    BankEntry *entries;
    unsigned char count;
    unsigned char pad1;
    unsigned char pad2;
    unsigned char flag;
    unsigned char pad3[8];
} BankSlot;

extern BankSlot g_004ae370[];
extern int g_004c6334;
extern int g_004c6338;

void __fastcall t_403b90(void)
{
    BankSlot *m;
    int i;
    int count;

    m = &g_004ae370[g_004c6334];
    if (m->flag != 0) {
        g_004c6338 = (unsigned int)m->flag;
        return;
    }

    i = 0;
    count = (int)m->count;
    if (count <= 0) {
        g_004c6338 = -1;
        return;
    }

    for (; i < count; i++) {
        if (m->entries[i].flags & 2) {
            g_004c6338 = i;
            return;
        }
    }
    g_004c6338 = -1;
}
