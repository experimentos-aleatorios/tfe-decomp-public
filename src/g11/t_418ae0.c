/*
 * src/g.../t_418ae0.c -- Clean C reconstruction of 0x00418ae0 (55 B + 9 B align = 64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00418ae0..0x00418b20 (TU 11, GAME).
 * - Semantics: __fastcall leaf. ecx = object ptr, edx = flags, stack = extra value.
 *   If (flags & 0x20) set bit 0x40 in object byte at +0x2c. Append
 *   {obj, flags, extra} to table at 0x00a60120 (12-byte entries), incrementing
 *   counter at 0x004c63dc.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry418ae0 {
    void *obj;
    int flags;
    int extra;
} Entry418ae0;

extern int g_004c63dc;
extern Entry418ae0 g_00a60120[];

void __fastcall t_418ae0(void *obj, int flags, int extra)
{
    int idx;
    if (flags & 0x20) {
        *((unsigned char *)obj + 0x2c) |= 0x40;
    }
    idx = g_004c63dc;
    g_00a60120[idx].obj = obj;
    g_00a60120[idx].flags = flags;
    g_004c63dc = idx + 1;
    g_00a60120[idx].extra = extra;
}
