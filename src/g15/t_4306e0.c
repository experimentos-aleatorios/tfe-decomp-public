/*
 * src/game/t_4306e0.c -- Clean C reconstruction of 0x004306e0 (49 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004306e0..0x004306ff (TU 15, GAME region).
 * - Semantics: Selects a per-object index byte from an object's field at offset 0x2f2
 *   (using the second __fastcall argument if non-null, otherwise the first), then
 *   looks up a byte in the global table at 0x00a36b0c using offset + index * 40.
 *   The looked-up byte is stored through the output pointer and returned.
 * - Inputs: Obj *a (ECX), Obj *b (EDX, may be NULL), int off (stack +4),
 *   int *out (stack +8). Returns the stored byte value.
 * - Global: g_00a36b0c (byte table indexed by off + index * 40).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern unsigned char g_00a36b0c[];

typedef struct Obj {
    unsigned char pad[0x2f2];
    unsigned char val;
} Obj;

int __fastcall t_4306e0(Obj *a, Obj *b, int off, int *out)
{
    int v;
    if (b) v = b->val; else v = a->val;
    return *out = g_00a36b0c[off + v * 40];
}
