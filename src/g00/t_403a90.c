/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00403a90..0x00403b88 (248 B). Function t_403a90.
 */
typedef struct BankEntry {
    unsigned char pad0[4];
    unsigned int flags;
    unsigned short w8;
    unsigned short padA;
    unsigned char padC[0x10];
} BankEntry;

typedef struct BankSlot {
    BankEntry *entries;
    unsigned char count;
    unsigned char reserved[11];
} BankSlot;

typedef struct Table42e260 {
    void *entries;
    unsigned char count;
} Table42e260;

extern int g_004c6334;
extern BankSlot g_004ae370[];
extern void *g_004c631c;

extern char * __fastcall fn_42e260(Table42e260 *tbl, char *text, char *out, int section, int idx);

void __fastcall t_403a90(void)
{
    char buf[0x80];
    int var10;
    int sum;
    BankSlot *slot;
    int count;
    int ebp_off;
    int i;
    int j;

    slot = &g_004ae370[g_004c6334];
    count = slot->count;
    sum = 0;
    ebp_off = 0;

    for (j = 0; j < count; j++) {
        unsigned int flags = slot->entries[j].flags;
        if (!(flags & 0x400)) {
            if (flags & 0x20000)
                sum += 10;
            else
                sum += 20;
        }
    }

    var10 = (0xf0 - sum) / 2;

    for (i = 0; i < slot->count; i++) {
        unsigned int flags = slot->entries[i].flags;
        if (!(flags & 0x400)) {
            if (fn_42e260((Table42e260 *)&g_004ae370[g_004c6334], g_004c631c, buf, g_004c6334, i) != 0) {
                BankEntry *entry = &slot->entries[i];
                if (entry->flags & 0x10000)
                    entry->w8 = (unsigned short)(ebp_off + 0x10);
                else if (entry->flags & 0x200)
                    entry->w8 = (unsigned short)(ebp_off + 0xc8);
                else
                    entry->w8 = (unsigned short)(ebp_off + var10);
                if (slot->entries[i].flags & 0x20000)
                    ebp_off += 10;
                else
                    ebp_off += 20;
            }
        }
    }
}
