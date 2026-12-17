/*
 * src/g00/t_40cf80.c -- Clean C reconstruction of 0x0040cf80 (37 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040cf80..0x0040cfb0 (TU 0, GAME).
 * - Semantics: If the flag byte at g_00a37788[b] is odd, calls fn_42e7c0(b + 1, 0x400, 0x2666, 0, a).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry12 {
    unsigned char flag;
    unsigned char pad[11];
} Entry12; /* sizeof == 0x0c */

extern Entry12 g_00a37788[];
extern void __fastcall fn_42e7c0(int, int, int, int, int);

void __fastcall t_40cf80(int a, int b)
{
    if (g_00a37788[b].flag & 1) {
        fn_42e7c0(b + 1, 0x400, 0x2666, 0, a);
    }
}
