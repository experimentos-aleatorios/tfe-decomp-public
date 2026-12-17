/*
 * src/g00/t_409af0.c -- Clean C reconstruction of 0x00409af0 (51 B + 13 B align = 64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00409af0..0x00409b30 (TU 0, GAME).
 * - Semantics: Returns 1 and clears a field when all conditions hold:
 *     (obj->flags & 1) != 0, g_00a68fc2 == 3, and g_004b5c58->field44 != 0.
 *   Otherwise returns 0. __fastcall (ecx = obj).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj {
    char pad0[0x248];
    unsigned char flags;     /* 0x248 */
    char pad1[0x49];        /* 0x249 .. 0x291 */
    short field292;         /* 0x292 */
} Obj;

typedef struct PtrObj {
    char pad0[0x44];
    short field44;           /* 0x44 */
} PtrObj;

extern short g_00a68fc2;
extern PtrObj *g_004b5c58;

int __fastcall t_409af0(Obj *self)
{
    if ((self->flags & 1) && g_00a68fc2 == 3 && g_004b5c58->field44 != 0) {
        self->field292 = 0;
        return 1;
    }
    return 0;
}
