/*
 * src/g00/t_410e70.c -- Clean C reconstruction of 0x00410e70 (49 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00410e70..0x00410eb0 (TU 0, GAME).
 * - Semantics: If obj->flags has 0x10000000 set, adjusts node->field_10 by
 *   (g_004c6538 - node->field_14), then clears that flag bit.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Node_410e70 {
    unsigned char pad0[0x10];
    int field_10;
    int field_14;
} Node_410e70;

typedef struct Mid_410e70 {
    unsigned char pad0[0x8];
    Node_410e70 *node;
} Mid_410e70;

typedef struct Obj_410e70 {
    Mid_410e70 *mid;
    unsigned char pad1[0x24];
    unsigned int flags;
} Obj_410e70;

extern int g_004c6538;

void __fastcall t_410e70(Obj_410e70 *obj)
{
    Node_410e70 *node = obj->mid->node;
    if (obj->flags & 0x10000000u) {
        int delta = g_004c6538 - node->field_14;
        node->field_10 += delta;
        obj->flags &= 0xefffffffu;
    }
}
