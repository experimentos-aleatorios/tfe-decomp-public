/*
 * probes/r_4249b0/cand.c -- Clean C reconstruction of 0x004249b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004249b0 (TU 12, 152 B).
 * - __fastcall, ret $0x8 => 4 args total (ecx, edx, 2 stack).
 * - If g_004c63ec is set, clears *(short*)arg2 and returns.
 * - Otherwise decodes arg4 into 3 byte indices, looks up g_00a30b5c[idx2]
 *   and its sub-table at +0x30[idx0]. If present, fills a struct at arg2,
 *   stores it in g_004c63ec, and calls fn_42e740.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 */

extern unsigned short *g_004c63ec;
extern int g_004c6560;
extern int g_00a30b5c[];
extern short g_00a37cd6;

extern void __fastcall fn_42e740(int slot, int a, int b, int c);

typedef struct S4249b0 {
    short f0;
    short pad2;
    short f4;
    short f6;
    int   f8;
    int   fc;
    char  pad10[0x2e];
    short f3e;
    int   f40;
} S4249b0;

void __fastcall t_4249b0(int a, S4249b0 *b, int c, int d)
{
    int *entry;
    int idx0;
    int idx1;
    int idx2;
    int sub;

    (void)a;
    (void)c;

    if (g_004c63ec) {
        b->f0 = 0;
        return;
    }

    {
        int v = d;
        idx0 = v & 0xFF;
        v >>= 8;
        idx1 = v & 0xFF;
        idx2 = (v >> 8) & 0xFF;
    }

    entry = (int *)g_00a30b5c[idx2];
    if (entry) {
        sub = entry[idx0 + 12];
        if (sub) {
            b->f0 = 0x2e;
            b->f8 = g_00a30b5c[idx2];
            b->fc = 0;
            b->f4 = (short)idx0;
            b->f6 = (short)idx1;
            b->f3e = 0x32;
            b->f40 = 0;
            g_004c63ec = (unsigned short *)b;
            fn_42e740((int)g_00a37cd6, 0x2666, 0, g_004c6560);
        }
    }
}
