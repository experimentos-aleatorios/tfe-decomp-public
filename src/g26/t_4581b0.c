typedef struct SlotObj { char pad[0x100]; void *field_100; int field_104; int field_108; int field_10c; int field_110; } SlotObj;
extern int g_00534928[24];
extern SlotObj *g_00534988[24];

int __fastcall t_4581b0(unsigned int param)
{
    int slot;
    int i;
    for (i = 0; i < 24; i++) {
        if ((param >> i) & 1U) {
            slot = i;
            break;
        }
    }
    if (slot == -1)
        return -1;
    if (g_00534988[slot] == 0)
        return 0;
    {
        unsigned int v = (unsigned int)g_00534928[slot] & 0xFU;
        if (v == 2) return 1;
        return v == 1;
    }
}
