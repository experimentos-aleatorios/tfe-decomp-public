/*
 * probes/r_412e00/READABLE.c -- Clean C reconstruction of 0x00412e00 (303 B code / 304 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00412e00..0x00412f30 (TU 8, GAME region); 9 direct callers.
 * - Semantics: __fastcall unsigned char t_412e00(short k1, short k2). Looks up two
 *   items via fn_414980; requires p1 != NULL with (p1->f2c & 4) and p2 != NULL with
 *   !(p2->f2c & 4), otherwise returns 0. Calls fn_415290(p2, 5), builds Vec3s
 *   pos = {-p2->x, p2->y, p2->z}, checks squared distance from g_004c6560
 *   (f200>>8, f204>>4, f208>>8) to p2 against 0x64000 and calls fn_430790 if
 *   closer, spawns effects via fn_424b60 (0x25 and 0x24), plays sound via
 *   fn_42e740(g_00a37c40, 0x2666, 2, 0), clears bit 2 in p1->f24 and bit 0 in
 *   p1->f2c, and returns 1.
 * - Globals: g_004c6560 (Player *), g_00a37c40 (short).
 * - Callees: fn_414980, fn_415290, fn_430790, fn_424b60, fn_42e740.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 304/304 B built, 0 differing bytes vs 303 B target code,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Vec3s {
    short x;
    short y;
    short z;
} Vec3s;

typedef struct Item_414980 {
    unsigned char _p0[0x0c];
    short x;
    short y;
    short z;
    unsigned char _p1[0x20 - 0x12];
    int f20;
    int f24;
    unsigned char _p2[0x2c - 0x28];
    unsigned char f2c;
} Item_414980;

typedef struct Player {
    unsigned char _p0[0x200];
    int f200;
    int f204;
    int f208;
} Player;

extern Player *g_004c6560;
extern short g_00a37c40;

extern Item_414980 * __fastcall fn_414980(int key);
extern void __fastcall fn_415290(Item_414980 *p, int a2);
extern void __fastcall fn_430790(Player *p, int a2, int a3, int a4, Vec3s *pos);
extern void __fastcall fn_424b60(Vec3s *pos, int a2, int a3, int a4);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);

unsigned char __fastcall t_412e00(short k1, short k2)
{
    Item_414980 *p1;
    Item_414980 *p2;
    Vec3s pos;
    int dx, dy, dz;

    p1 = fn_414980(k1);
    if (!p1 || !(p1->f2c & 4)) {
        return 0;
    }

    p2 = fn_414980(k2);
    if (!p2 || (p2->f2c & 4)) {
        return 0;
    }

    fn_415290(p2, 5);

    pos.x = (short)-p2->x;
    pos.y = p2->y;
    pos.z = p2->z;

    dx = (g_004c6560->f200 >> 8) - p2->x;
    dy = (g_004c6560->f204 >> 4) - p2->y;
    dz = (g_004c6560->f208 >> 8) - p2->z;

    if (dx * dx + dy * dy + dz * dz < 0x64000) {
        fn_430790(g_004c6560, 0, 0, 0x23, &pos);
    }

    fn_424b60(&pos, 0x25, p2->f20, 1);
    fn_424b60(&pos, 0x24, 0x808080, 0);
    fn_42e740(g_00a37c40, 0x2666, 2, 0);

    p1->f24 &= ~4;
    p1->f2c &= ~1;

    return 1;
}
