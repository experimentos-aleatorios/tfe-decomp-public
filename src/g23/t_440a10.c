/*
 * src/g23/t_440a10.c -- Clean C reconstruction of 0x00440a10 (117 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00440a10..0x00440a90 (TU 23, GAME), __fastcall(arg).
 * - Semantics: Queries active entity flags (+0x248, +0x294, +0x2ec) and global
 *   state bitmask g_00a5c7b4; returns g_00a366c0 on the fast clear path, -1 if
 *   busy or blocked, or 1/0 for bit-masked arg codes 8/2.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Ent {
    unsigned char pad0[0x248];
    unsigned int field_248;
    unsigned char pad24c[0x294 - 0x24c];
    unsigned int field_294;
    unsigned char pad298[0x2ec - 0x298];
    unsigned char field_2ec;
} Ent;

extern Ent *g_004c6560;
extern unsigned short g_00a5c7b4;
extern int g_00a366c0;

int __fastcall t_440a10(int arg)
{
    Ent *e = g_004c6560;
    if ((g_00a5c7b4 & 0x50) && !(e->field_294 & 0x1000) &&
        !(e->field_248 & 0x20) && e->field_2ec == 0)
        return g_00a366c0;
    if (e->field_2ec != 0)
        return -1;
    arg &= 0x500a;
    if (arg != 0x5002 || !(e->field_248 & 0x10000)) {
        arg &= 0xa;
        if (arg == 8) return 1;
        if (arg == 2) return 0;
        return -1;
    }
    return -1;
}
