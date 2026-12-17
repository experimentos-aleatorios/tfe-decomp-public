/*
 * src/g00/t_421820.c -- Clean C reconstruction of 0x00421820 (62 B + 2 B align = 64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00421820..0x0042185e (TU 12).
 * - Semantics: If (obj->flags & 0x100000) returns 1. Otherwise calls fn_4201e0(0xff),
 *   reads byte at g_00a362db[(obj->idx) << 4], and returns (result < byte).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct Obj {
    unsigned char pad0[0x250];
    unsigned int flags;
    unsigned char pad1[0x9e];
    unsigned char idx;
} Obj;

extern unsigned char g_00a362db[];
extern int __fastcall fn_4201e0(int);

int __fastcall t_421820(Obj *o)
{
    int r;
    unsigned char val;
    if (o->flags & 0x100000) return 1;
    r = fn_4201e0(0xff);
    val = g_00a362db[o->idx << 4];
    return r < val;
}
