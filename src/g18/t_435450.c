/*
 * PORT NOTES: 0x00435450 __fastcall(ecx=self, edx=param, stack=arg2), ret 4.
 */
typedef struct T435450Entry {
    short w0;
    short w2;
    int   slots[3];
    short w10;
    short w12;
} T435450Entry;

typedef struct T435450This {
    unsigned char pad[0x2f2];
    unsigned char field_2f2;
} T435450This;

extern T435450Entry g_004b36e8[];
extern short g_00a3722a;
extern short g_00a3722e;
extern short g_00a37232;
extern short g_00a37236;

short __fastcall t_435450(T435450This *self, unsigned int param, int arg2)
{
    unsigned int base;
    T435450Entry *ent;

    base = (self->field_2f2 >= 2) ? 1u : 0u;
    ent = &g_004b36e8[arg2 + base * 18];

    if (ent->w0 == g_00a3722e || ent->w2 == g_00a3722e) {
        if ((unsigned short)param == (unsigned int)ent->slots[g_00a37232]) {
            g_00a3722a = (short)arg2;
            g_00a37236 = 1;
            g_00a37232++;
            if (ent->slots[g_00a37232] == 0) {
                g_00a37232 = 0;
                g_00a3722e = ent->w10;
                ent->w12 = 1;
            }
            return 1;
        }
    }
    return 0;
}
