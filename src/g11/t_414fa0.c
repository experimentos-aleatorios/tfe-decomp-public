/*
 * probes/r_414fa0/READABLE.c -- clean C reconstruction of 0x00414fa0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00414fa0..0x00415034 (148 B code + 12 B align = 160 B span),
 *   region GAME / TU 11. Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 * - Signature: __fastcall t_414fa0(int owner [ecx], int idx [edx], int state [stack]).
 * - Semantics: per-actor animation/sound dispatcher keyed on the record index `idx`:
 *     * early-out when idx == 0, or when the state word is 7, 0x4d (77) or 0x63 (99);
 *     * idx 0x28..0x33 (40..51): play slot 0x2666 with table 0xa37cf0[idx], mode 1, owner = owner;
 *     * idx 0x14..0x1f (20..31): fn_42e5f0(owner, table 0xa37d00[idx]);
 *     * idx 0x3c..0x47 (60..71): play slot 0x2666 with table 0xa37cb0[idx], mode 2, owner = 0;
 *     * any other idx        : play slot 0x2666 with table 0xa37d26[idx], mode 1, owner = owner.
 *   The four tables are signed 16-bit (short) arrays indexed directly by `idx`
 *   (the original reads use the full index, i.e. the tables are pre-biased/bounded).
 * - Globals: g_00a37cf0, g_00a37cb0, g_00a37d00, g_00a37d26 (all short[]).
 * - Callees (both verified in src/): fn_42e5f0, fn_42e740.
 * - Verification: 160/160 B, 0 differing bytes, screen.py RESULT: PASS,
 *   strict lawcheck CLEAN, verify.py --plant PLANT OK.
 */

extern short g_00a37cf0[];
extern short g_00a37cb0[];
extern short g_00a37d00[];
extern short g_00a37d26[];

extern void __fastcall fn_42e5f0(int owner, int idx);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);

void __fastcall t_414fa0(int owner, int idx, int state)
{
    if (idx == 0)
        return;
    if (state == 7 || state == 0x4d || state == 0x63)
        return;

    if (idx >= 0x28 && idx < 0x34) {
        fn_42e740(g_00a37cf0[idx], 0x2666, 1, owner);
    } else if (idx >= 0x14 && idx < 0x20) {
        fn_42e5f0(owner, g_00a37d00[idx]);
    } else if (idx >= 0x3c && idx < 0x48) {
        fn_42e740(g_00a37cb0[idx], 0x2666, 2, 0);
    } else {
        fn_42e740(g_00a37d26[idx], 0x2666, 1, owner);
    }
}
