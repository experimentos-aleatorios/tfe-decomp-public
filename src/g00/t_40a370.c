/*
 * probes/r_40a370/READABLE.c
 *
 * MATCHED: 0x0040a370..0x0040a3f0 (125 B code / 128 B span, TU g00)
 * Verification: VERIFIED_MATCH_STOP (0 diff, 2/2 relocs, lawcheck CLEAN, PLANT OK)
 *
 * PORT NOTES:
 * - Compiler flags: default `/nologo /Gr /O2 /c` (MSVC 5.0 SP3).
 * - Sections: `.text` only (no `.rdata`/`.data`/`.bss`).
 * - Semantics: Computes a clamped vertical bound relative to the object's
 *   current/upward anchor, comparing against a queried position.
 * - Breakthrough: Writing `if (local[5] > local[1]) local[1] = local[5]; return local[1];`
 *   instead of early `return local[5];` flipped the final comparison at `+0x5f` from
 *   `cmp eax, ecx; jg` to `cmp ecx, eax; jle` (`d=4 -> 0`).
 */

typedef struct Vec2i {
    int x;
    int y;
} Vec2i;

typedef struct Obj {
    char pad00[0x34];
    int field_34;
    char pad38[0x6c];  /* 0x38..0xa3 */
    int field_a4;
    int field_a8;
    int field_ac;
    int field_b0;
    char padb4[0x134]; /* 0xb4..0x1e7 */
    int field_1e8;
} Obj;

typedef struct Param {
    char pad0[4];
    int field_4;
} Param;

extern void __fastcall fn_40c380(Obj *obj, int a, Vec2i *out);

int __fastcall t_40a370(Obj *obj, Param *p)
{
    int local[8];
    int anchor;

    anchor = obj->field_1e8;
    if (p) {
        local[1] = p->field_4;
    } else {
        fn_40c380(obj, anchor, (Vec2i *)&local[0]);
    }

    if (anchor == obj->field_34 ||
        anchor == obj->field_ac ||
        anchor == obj->field_b0) {
        return local[1];
    }

    {
        int a = obj->field_a8;
        if (obj->field_1e8 == a)
            a = obj->field_a4;
        fn_40c380(obj, a, (Vec2i *)&local[4]);
        if (local[5] > local[1])
            local[1] = local[5];
    }

    return local[1];
}
