/*
 * probes/r_44bda0/READABLE.c -- Clean C reconstruction of 0x0044bda0 (51 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044bda0..0x0044bde0 (TU 24, GAME).
 * - Semantics: If object's 0x24c flags don't have bit 0x20 and global count
 *   g_00a36574 < 10, sets bit 0x20, appends object pointer to g_00a36578
 *   array, and increments count.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj44bda0 {
    unsigned char pad0[0x24c];
    unsigned int flags; /* 0x24c */
} Obj44bda0;

typedef struct ObjRegistry {
    int count;                 /* 0x00 */
    Obj44bda0 *list[10];       /* 0x04 */
} ObjRegistry;

extern ObjRegistry g_00a36574;

void __fastcall t_44bda0(Obj44bda0 *obj)
{
    unsigned int flags;

    flags = obj->flags;
    if (flags & 0x20) {
        return;
    }
    if (g_00a36574.count >= 10) {
        return;
    }
    flags |= 0x20;
    obj->flags = flags;
    g_00a36574.list[g_00a36574.count] = obj;
    g_00a36574.count = g_00a36574.count + 1;
}
