/*
 * src/g18/t_449090.c -- Clean C reconstruction of 0x00449090 (216 B code / 224 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00449090..0x00449168 (TU 24).
 * - Input: this pointer in ECX (__fastcall); no explicit value parameters.
 * - Semantics: calls fn_44bde0, applies an info--table update when flags permit,
 *   then scans four table slots for the linked object and copies its coords.
 * - Globals/structs: Thing offsets 0x20/0x24/0x40/0x210/0x248/0x2f2/0x324/0x334;
 *   Info offsets 0x02/0x05/0x0c; Slot table g_00a30c00[kind][slot].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 216 code B / 224 span B; 0 differing bytes; lawcheck CLEAN;
 *   verify.py --plant PLANT OK.
 */

typedef struct Info {
    unsigned char pad00[2];
    unsigned char count;
    unsigned char pad03[2];
    unsigned char percent;
    unsigned char pad06[6];
    unsigned short *table;
} Info;

typedef struct Thing {
    unsigned char pad000[0x20];
    struct Thing *link;
    Info *info;
    unsigned char pad028[0x18];
    unsigned short src40;
    unsigned short src42;
    unsigned short src44;
    unsigned char pad046[0x1ca];
    unsigned short dst210;
    unsigned short dst212;
    unsigned short dst214;
    unsigned char pad216[0x32];
    unsigned int flags248;
    unsigned char pad24c[0xa6];
    unsigned char kind;
    unsigned char pad2f3[0x31];
    int value324;
    unsigned char pad328[0x0c];
    int value334;
} Thing;

typedef struct Slot {
    void *ptr;
    void *next;
} Slot;

extern Slot g_00a30c00[256][4];
extern void __fastcall fn_44bde0(Thing *p);
extern void __fastcall fn_40fce0(Thing *p, int value, int arg3, int arg4);

void __fastcall t_449090(Thing *p)
{
    int kind = (unsigned char)p->kind;
    Thing *other = p->link;
    int i;

    fn_44bde0(p);

    if (other != 0) {
        if ((p->flags248 & 0x780000) != 0) {
            Info *info = p->info;
            if (info != 0) {
                int count = info->count;
                int value = info->table[count - 1];

                fn_40fce0(p, value, 0, 0);
                p->value324 = ((value - 1) * info->percent) / 100;
                p->value334 = p->value324;
            }
            p->flags248 |= 0x80000;
        }

        for (i = 0; i < 4; i++) {
            Slot *slot = &g_00a30c00[kind][i];
            if (slot->ptr != 0 && slot->ptr == other) {
                p->dst210 = other->src40;
                p->dst212 = other->src42;
                p->dst214 = other->src44;
                p->link = 0;
                slot->next = 0;
            }
        }
    }
}
