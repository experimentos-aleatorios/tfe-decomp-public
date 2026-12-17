/*
 * probes/r_42ef10/READABLE.c -- Clean C reconstruction of 0x0042ef10 (84 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042ef10..0x0042ef70 (TU 14, GAME).
 * - Semantics: Loops over 24 entries (stride 0x14) at g_00a37260. For each, calls
 *   fn_42ee70(i); if nonzero and the entry's referenced object has bit 0x02 set in its
 *   flags byte at +8, zeroes the entry's word at +0x0c, calls fn_42e5c0(0, i), and returns.
 *   Otherwise continues; on exhaustion clears bit 0x20000000 of the dword at *g_004b5c58.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 84/84 B code, 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct Obj {
    unsigned char pad[8];
    unsigned char flags;
} Obj;

typedef struct Entry {
    Obj *p;
    unsigned char pad4[8];
    unsigned short w;
    unsigned char pad14[6];
} Entry; /* sizeof == 0x14 */

extern Entry g_00a37260[];
extern int *g_004b5c58;
extern short __fastcall fn_42ee70(int);
extern void __fastcall fn_42e5c0(int, int);

void __fastcall t_42ef10(void)
{
    int i = 0;
    Entry *e = g_00a37260;
    unsigned char bl = 0x02;
    for (; (int)e < (int)(g_00a37260 + 24); e++, i++) {
        short r = fn_42ee70(i);
        if (r != 0 && (e->p->flags & bl)) {
            g_00a37260[i].w = 0;
            fn_42e5c0(0, i);
            return;
        }
    }
    *g_004b5c58 &= 0xdfffffff;
}
