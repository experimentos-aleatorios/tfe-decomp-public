/*
 * src/g00/t_42ba50.c -- Clean C reconstruction of 0x0042ba50 (128 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042ba50..0x0042bb30 (TU 14, GAME).
 * - Semantics: If esi->flags (0x24c) has 0x00400000 set, returns 0. Otherwise reads
 *   g_004c6560->f_2f3, builds a color/key value, calls fn_424b60; if it returns 0,
 *   returns 0. Then if esi->f_2f2 <= 3 sets esi->f_30a=0x42, esi->f_30b=0x7f.
 *   Calls fn_42e740(g_00a37cd0, 0x2666, 0, esi), sets the 0x00400000 flag, returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes, lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct Obj {
    unsigned char _p0[0x24c];
    int flags;
    unsigned char _p1[0x2f2 - 0x250];
    unsigned char f_2f2;
    unsigned char _p2[0x30a - 0x2f3];
    unsigned char f_30a;
    unsigned char f_30b;
} Obj;

typedef struct G4c {
    unsigned char _p[0x2f3];
    unsigned char f_2f3;
} G4c;

extern G4c *g_004c6560;
extern short g_00a37cd0;
extern int __fastcall fn_424b60(int, int, int, int);
extern void __fastcall fn_42e740(int, int, int, Obj*);

int __fastcall t_42ba50(Obj *esi)
{
    if (!(esi->flags & 0x00400000)) {
        unsigned char b = g_004c6560->f_2f3;
        unsigned int val = ((unsigned int)b << 16) + 9;
        val |= 0x0700;
        if (fn_424b60(0, 0x13, 0, val) != 0) {
            if (esi->f_2f2 <= 3) {
                esi->f_30a = 0x42;
                esi->f_30b = 0x7f;
            }
            fn_42e740(g_00a37cd0, 0x2666, 0, esi);
            esi->flags |= 0x00400000;
            return 1;
        }
    }
    return 0;
}
