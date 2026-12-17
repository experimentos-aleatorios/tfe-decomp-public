/*
 * src/GAME/t_414b70.c -- Clean C reconstruction of 0x00414b70 (118 B + 10 B align = 128 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00414b70..0x00414be6 (TU 11, GAME).
 * - Semantics: Fastcall predicate taking an object pointer (ecx). Reads a global state
 *   pointer (g_004c6560). Returns 1 if the object is "out of range" along X or Y
 *   according to flags in obj->flags (0x28): bit 0x20 (Y too low), 0x10 (Y too high)
 *   compare obj->field10 against (g->field208 >> 8); bit 0x80 (X too low),
 *   0x40 (X too high) compare obj->field0c against (g->field200 >> 8). Else 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes, lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct GameObj {
    char pad0[0x0c];
    short x;          /* 0x0c */
    char pad1[2];
    short y;          /* 0x10 */
    char pad2[0x16];
    int flags;        /* 0x28 */
} GameObj; /* sizeof >= 0x2c */

typedef struct GlobalState {
    char pad0[0x200];
    int field200;     /* 0x200 */
    int pad204;       /* 0x204 */
    int field208;     /* 0x208 */
} GlobalState; /* sizeof >= 0x20c */

extern GlobalState *g_004c6560;

int __fastcall t_414b70(GameObj *obj)
{
    int threshold = g_004c6560->field208 >> 8;
    int flags = obj->flags;

    if (flags & 0x20) {
        if (obj->y < threshold)
            return 1;
    }
    if (flags & 0x10) {
        if (obj->y > threshold)
            return 1;
    }

    threshold = g_004c6560->field200 >> 8;
    if (flags & 0x80) {
        if (obj->x < threshold)
            return 1;
    }
    if (flags & 0x40) {
        if (obj->x > threshold)
            return 1;
    }
    return 0;
}
