/*
 * src/g48/t_47dc10.c -- Clean C reconstruction of 0x0047dc10 (15 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047dc10..0x0047dc1f (TU 48); 15 bytes of code plus a
 *   1-byte alignment pad.
 * - Semantics: read the context pointer from g_00a7b3c8, take the slot stored
 *   at offset 0x3c of that context, then dispatch the third method (vtable
 *   slot 2) of the slot with the slot itself as the sole stack argument.
 *   The compiler uses ECX as a scratch register when loading the vtable.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 span bytes, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Slot Slot;

typedef struct VTable {
    void (__stdcall *fn0)(Slot *self);
    void (__stdcall *fn1)(Slot *self);
    void (__stdcall *fn2)(Slot *self);
} VTable;

struct Slot {
    VTable *vtable;
};

typedef struct Context {
    unsigned char pad[0x3c];
    Slot *slot;
} Context;

extern Context *g_00a7b3c8;

void __fastcall t_47dc10(void)
{
    Slot *slot = g_00a7b3c8->slot;
    slot->vtable->fn2(slot);
}
