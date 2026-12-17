/*
 * probes/r_40cc30/READABLE.c -- Clean C reconstruction of 0x0040cc30
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040cc30..0x0040cd60 (292 B code / 304 B span)
 * - Semantics: Handles a player/entity action based on field_307 state.
 *   Early-outs on various flags, then dispatches via switch on field_307-1
 *   to adjust rotation/angle fields or perform an action lookup.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py RESULT PASS (304 B built, 0 differing bytes, 13 relocs);
 *   lawcheck --strict-code CLEAN; verify.py --plant PLANT OK.
 */

typedef struct Entity {
    char pad0[0x218];
    short field_218;          /* 0x218 */
    short pad21A;
    short field_21C;          /* 0x21C */
    char pad21E[0x248 - 0x21E];
    unsigned int field_248;   /* 0x248 */
    char pad24C[0x294 - 0x24C];
    unsigned int field_294;   /* 0x294 */
    char pad298[0x2BC - 0x298];
    short field_2BC;          /* 0x2BC */
    char pad2BE[0x2EC - 0x2BE];
    unsigned char field_2EC;  /* 0x2EC */
    char pad2ED[0x2F1 - 0x2ED];
    unsigned char field_2F1;  /* 0x2F1 */
    char pad2F2[0x304 - 0x2F2];
    unsigned char field_304;  /* 0x304 */
    char pad305[0x307 - 0x305];
    unsigned char field_307;  /* 0x307 */
} Entity;

typedef struct TableEntry {
    unsigned int field_0;     /* 0x00 */
    unsigned int field_4;     /* 0x04 */
    unsigned short field_8;   /* 0x08 */
    char padA[0x24 - 0x0A];
} TableEntry; /* sizeof == 0x24 */

extern TableEntry *g_00a2fa00;
extern void *__fastcall fn_440a10(void *p);
extern void __fastcall fn_4409f0(void *p);
extern void __fastcall fn_40ca20(Entity *ent, int param);
extern void __fastcall fn_424b60(Entity *ent, int a, int b, int c);

void __fastcall t_40cc30(Entity *ent, short idx)
{
    TableEntry *entry;
    void *arg;

    entry = &g_00a2fa00[(short)idx];
    arg = (void *)entry->field_0;
    if (ent->field_248 & 1) {
        fn_4409f0(fn_440a10(arg));
    }

    if (ent->field_2F1)
        return;
    if (ent->field_2EC)
        return;
    if (ent->field_294 & 0x800)
        return;
    if (ent->field_248 & 0x20)
        return;
    if (ent->field_294 & 0x1000)
        return;
    if (ent->field_304 == 0x38)
        return;
    if (ent->field_304 == 0x39)
        return;

    switch (ent->field_307) {
    case 1:
        ent->field_21C += 0x0E00;
        break;
    case 2:
        ent->field_21C += (short)0xF200;
        break;
    case 3:
        ent->field_218 += (short)0xF200;
        break;
    case 4:
        ent->field_218 += 0x0E00;
        break;
    case 5:
        break;
    case 6:
        if (ent->field_248 & 0x400)
            return;
        {
            TableEntry *e2 = &g_00a2fa00[ent->field_2BC];
            if (e2->field_4 & 0x10000000) {
                fn_40ca20(ent, e2->field_8 & 0xFFF);
            } else {
                fn_424b60(ent, 0x27, 0, 0);
            }
        }
        break;
    default:
        break;
    }
}
