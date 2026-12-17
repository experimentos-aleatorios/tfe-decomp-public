/*
 * src/g11/t_415b80.c -- Clean C reconstruction of 0x00415b80 (91 B + 5 B align = 96 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00415b80..0x00415be0 (TU 11, leaf function, 1 direct caller).
 * - Semantics: Linear search of the 432-entry object pointer table g_00a312e4
 *   (0x00a312e4..0x00a319a4). An entry qualifies when its pointer is non-null,
 *   its data pointer at +0x04 is non-null, the requested attribute mask ANDs
 *   non-zero against the flag word at +0x28, the "in use" bit (+0x2C, bit 0) is
 *   set, and its array of 16-bit tags at +0x32 (count = unsigned byte at +0x2D)
 *   contains the requested tag. Returns that object, or 0 if no entry matches.
 * - Inputs: __fastcall arg1 (ECX) = 16-bit tag searched in the tag list (kept in a
 *   stack slot, compared zero-extended as an int); arg2 (EDX) = flag mask.
 * - Struct layout: the tag list is a variable-length trailing array, so the
 *   structure is declared with tags[1] and indexed as a normal array.
 * - The table walk compares the raw pointer as a signed int against the table end
 *   (matching the compiler's `cmp $end / jl` loop form); +0x2D is widened through
 *   an int so the tag loop uses a signed `jle` pre-test.
 * - Globals: g_00a312e4 (object pointer table). No IAT imports, no strings.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj {
    struct Obj    *link;       /* +0x00 next/related object */
    void          *data;       /* +0x04 per-object data, must be live */
    unsigned char  pad08[0x20];
    int            flags;      /* +0x28 attribute bits, tested against the mask */
    unsigned char  state;      /* +0x2C bit 0 = object in use */
    unsigned char  tagCount;   /* +0x2D number of entries in tags[] */
    unsigned char  pad2E[4];
    unsigned short tags[1];    /* +0x32 variable-length tag list */
} Obj; /* sizeof == 0x34 */

extern Obj *g_00a312e4[432];

Obj *__fastcall t_415b80(int tag, int mask)
{
    Obj **slot;
    Obj  *obj;
    int   tagCount;
    int   i;

    for (slot = g_00a312e4; (int)slot < (int)(g_00a312e4 + 432); slot++) {
        obj = *slot;
        if (obj == 0 || obj->data == 0) {
            continue;
        }
        if ((mask & obj->flags) == 0 || (obj->state & 1) == 0) {
            continue;
        }
        tagCount = obj->tagCount;
        for (i = 0; i < tagCount; i++) {
            if (obj->tags[i] == tag) {
                return obj;
            }
        }
    }
    return 0;
}
