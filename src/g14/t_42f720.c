/*
 * probes/r_42f720/READABLE.c -- Clean C reconstruction of 0x0042f720 (57 B + 7 B align = 64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042f720..0x0042f758 (TU 14, GAME), 5 direct callers.
 * - Semantics: Given an object pointer (ecx) and a byte (dl), clears selected flag bits
 *   (0x02000018) in the 32-bit field at +0x294, sets byte fields at +0x302..+0x309 to
 *   0/0x7f/param, i.e. resets per-object state fields.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj {
    unsigned char pad0[0x294];
    int flags;          /* 0x294 */
    unsigned char pad298[0x302 - 0x298];
    unsigned char f302; /* 0x302 */
    unsigned char f303; /* 0x303 */
    unsigned char pad304[1];
    unsigned char f305; /* 0x305 */
    unsigned char f306; /* 0x306 */
    unsigned char pad307[1];
    unsigned char f308; /* 0x308 */
    unsigned char f309; /* 0x309 */
} Obj;

void __fastcall t_42f720(Obj *o, unsigned char x)
{
    int v = o->flags;
    o->f306 = 0x7f;
    v &= 0xFDFFFFE7;
    o->f305 = x;
    o->flags = v;
    o->f309 = 0;
    o->f308 = 0;
    o->f303 = 0;
    o->f302 = 0;
}
