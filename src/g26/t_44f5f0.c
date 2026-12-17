/*
 * src/g26/t_44f5f0.c -- Clean C reconstruction of 0x0044f5f0 (48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044f5f0..0x0044f620 (TU 26, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

/*
 * probes/r_44f5f0/cand.c -- Clean C reconstruction of 0x0044f5f0 (35 B)
 */
typedef struct SubChild {
    unsigned char pad0[6];
    unsigned short field_6;
} SubChild;
typedef struct SubObj {
    unsigned char pad0[0x14];
    SubChild *child_14;
    SubChild *child_18;
} SubObj;
typedef struct Entity {
    unsigned char pad0[0x38];
    SubObj *sub_38;
} Entity;

unsigned short __fastcall t_44f5f0(Entity *ent)
{
    if (ent != 0) {
        SubObj *sub = ent->sub_38;
        if (sub != 0) {
            SubChild *c14 = sub->child_14;
            SubChild *c18 = sub->child_18;
            if (c14 != 0) {
                return c14->field_6;
            }
            if (c18 != 0) {
                return c18->field_6;
            }
        }
    }
}
