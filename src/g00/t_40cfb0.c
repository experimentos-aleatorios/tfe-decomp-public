/*
 * src/g00/t_40cfb0.c -- Clean C reconstruction of 0x0040cfb0 (55 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040cfb0..0x0040cff0 (TU 0, GAME).
 * - Semantics: If g_00a37788[idx].flags bit 0 is set and (fn_418d80() & 0x3f) < 0x1f,
 *   calls fn_42e7c0(idx + 1, 0x400, 0x2666, 0, param).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry12 {
    unsigned char flags;
    unsigned char pad[11];
} Entry12; /* sizeof == 0x0c */

extern Entry12 g_00a37788[];
extern int __fastcall fn_418d80(void);
extern void __fastcall fn_42e7c0(int a, int b, int c, int d, int e);

void __fastcall t_40cfb0(int param, int idx)
{
    int slot = idx;
    int val = param;
    if (g_00a37788[slot].flags & 1) {
        int r = fn_418d80();
        if ((r & 0x3f) < 0x1f) {
            fn_42e7c0(slot + 1, 0x400, 0x2666, 0, val);
        }
    }
}
