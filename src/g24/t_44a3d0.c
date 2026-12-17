/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044a3d0..0x0044a429 (89 B code, 96 B span incl. alignment nops)
 * - TU: GAME / TU 24 | direct callers: 1
 * - Function: void __fastcall t_44a3d0(S44a3d0 *p)  (ecx = p)
 *
 * Semantics:
 * - Iterates 48 entries: slots at p+0x30, 16-bit flags at p+0xF0.
 * - For each slot i: if slot[i] != NULL, read inner = *(slot[i]+0x38);
 *   if inner->f4 != 0, set flags[i] = 0x0080; else clear bit 7 of flags[i] low byte
 *   (andb $0x7f), preserving high byte. If slot[i] == NULL, flags[i] unchanged.
 * - Post-loop: if slot[9]  != NULL, flags[9]  |= 0x2000.
 *              if slot[18] != NULL, flags[18] |= 0x2000.
 *
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0
 * Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN, verify.py --plant PLANT OK
 */

typedef struct S44a3d0_NodeInner {
    unsigned char pad0[4];
    unsigned char f4;
} S44a3d0_NodeInner;

typedef struct S44a3d0_Node {
    unsigned char pad0[0x38];
    S44a3d0_NodeInner *inner;
} S44a3d0_Node;

typedef struct S44a3d0 {
    unsigned char pad_00[0x30];
    S44a3d0_Node *slots[48];    /* +0x30 */
    unsigned short flags48[48];  /* +0xF0 */
} S44a3d0;

void __fastcall t_44a3d0(S44a3d0 *p)
{
    int i;
    S44a3d0_Node **slot;
    unsigned short *flag;

    flag = p->flags48;
    slot = p->slots;
    for (i = 48; i != 0; i--) {
        S44a3d0_Node *v = *slot;
        if (v != 0) {
            S44a3d0_NodeInner *u = v->inner;
            if (u->f4 != 0) {
                *flag = 0x0080;
            } else {
                *(unsigned char *)flag &= 0x7Fu;
            }
        }
        slot++;
        flag++;
    }

    if (p->slots[9] != 0) {
        p->flags48[9] |= 0x2000;
    }
    if (p->slots[18] != 0) {
        p->flags48[18] |= 0x2000;
    }
}
