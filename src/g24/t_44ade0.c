/*
 * probes/r_44ade0/READABLE.c -- Clean C reconstruction of PC.EXE 0x0044ade0 (376 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044ade0..0x0044af60 (TU 24, GAME region), __fastcall,
 *   one 32-bit argument in ECX, no return value.
 * - Semantics: plays the "menu / CDAudio" style sound cue belonging to a
 *   selectable slot. The argument is a sparse slot id (2..33); each valid id
 *   maps to one signed 16-bit sound index in the global short table at
 *   0x00a37ca8, which is handed to fn_42e740(id, 0x2666, 2, 0). Unknown ids
 *   fall through to the default arm and use index 15.
 * - Codegen: the sparse id range makes MSVC 5.0 SP3 emit a two-level dispatch
 *   (byte index table at 0x44af38 over [arg-2 .. arg-2+31], dword target table
 *   at 0x44af04). Ids 28 and 32 intentionally share table index 0, so both map
 *   to g_00a37ca8[0]. The switch is written with the original id values so the
 *   jump tables come out byte-identical.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 376/376 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern short g_00a37ca8[];

extern void __fastcall fn_42e740(int id, int arg, int a, int b);

void __fastcall t_44ade0(int arg)
{
    switch (arg) {
    case 28:
    case 32:
        fn_42e740(g_00a37ca8[0], 0x2666, 2, 0);
        break;
    case 2:
        fn_42e740(g_00a37ca8[1], 0x2666, 2, 0);
        break;
    case 4:
        fn_42e740(g_00a37ca8[2], 0x2666, 2, 0);
        break;
    case 5:
        fn_42e740(g_00a37ca8[3], 0x2666, 2, 0);
        break;
    case 3:
        fn_42e740(g_00a37ca8[9], 0x2666, 2, 0);
        break;
    case 12:
        fn_42e740(g_00a37ca8[4], 0x2666, 2, 0);
        break;
    case 13:
        fn_42e740(g_00a37ca8[5], 0x2666, 2, 0);
        break;
    case 15:
        fn_42e740(g_00a37ca8[6], 0x2666, 2, 0);
        break;
    case 14:
        fn_42e740(g_00a37ca8[8], 0x2666, 2, 0);
        break;
    case 30:
        fn_42e740(g_00a37ca8[7], 0x2666, 2, 0);
        break;
    case 33:
        fn_42e740(g_00a37ca8[12], 0x2666, 2, 0);
        break;
    default:
        fn_42e740(g_00a37ca8[15], 0x2666, 2, 0);
        break;
    }
}
