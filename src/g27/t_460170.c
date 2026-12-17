/*
 * probes/r_460170/READABLE.c -- Clean C reconstruction of 0x00460170
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00460170..0x004601a8 (56 B code / 64 B span, TU 27).
 * - Semantics: __fastcall(this in ECX). Calls fn_45f720(this), then iterates
 *   16 slots in an array of node pointers at this+0: for each non-null node,
 *   if node->field_18 is non-null calls fn_49d450 on it, then calls fn_49d450
 *   on the node itself.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (64 B, 0 differing), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Node460170 {
    char pad0[0x18];
    void *field_18;
} Node460170;

typedef struct Obj460170 {
    Node460170 *slots[16];
} Obj460170;

extern void __fastcall fn_45f720(Obj460170 *self);
extern void __cdecl fn_49d450(void *p);

void __fastcall t_460170(Obj460170 *self)
{
    int i;
    Node460170 **slot;

    fn_45f720(self);

    slot = self->slots;
    for (i = 16; i != 0; i--) {
        Node460170 *node = *slot;
        if (node != 0) {
            if (node->field_18 != 0) {
                fn_49d450(node->field_18);
            }
            fn_49d450(node);
        }
        slot++;
    }
}
