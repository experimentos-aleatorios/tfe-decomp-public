/*
 * src/g14/t_42e740.c -- Clean C reconstruction of 0x0042e740 (120 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e740..0x0042e7b7 (TU 14, GAME region; 98 direct callers).
 * - Semantics: submits one queued "slot" of the per-object table at 0x00a37774
 *   (12-byte records, one per slot index):
 *     * slot index 0 is never submitted, and a record is only submitted when
 *       its flag byte (record offset 8) has bit 0 set;
 *     * fn_42e660 (0x42e660) validates the request -- a non-zero result
 *       aborts the submission;
 *     * fn_42e850 (0x42e850) uploads the 0x400-byte payload of that record --
 *       a non-zero result aborts the submission;
 *     * fn_418b20 (0x418b20) finally submits the primitive:
 *           prim = slot * 0x10000 + 0x400
 *           xy   = ((a * 0x100) + (short)b) * 0x100 + 0x40
 *           z    = c
 * - Globals: ObjSlot g_00a37774[] (record stride 12 B, flag byte at +8).
 * - Calling convention: __fastcall -- slot in ECX, a in EDX, b on the stack
 *   (+4), c on the stack (+8).  The callees use the same convention
 *   (two register words plus up to three stack words).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 120/120 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct ObjSlot {
    unsigned char payload[8];
    unsigned char flags;   /* bit 0 = slot is drawable */
    unsigned char pad[3];
} ObjSlot; /* sizeof == 12 */

extern ObjSlot g_00a37774[];

extern int  __fastcall fn_42e660(int slot, int b, int c);
extern int  __fastcall fn_42e850(ObjSlot *rec, int size, int a, int b, int c);
extern void __fastcall fn_418b20(int prim, int xy, int c);

void __fastcall t_42e740(int slot, int a, int b, int c)
{
    int prim, xy;

    if (slot == 0)
        return;
    if ((g_00a37774[slot].flags & 1) == 0)
        return;

    if (fn_42e660(slot, b, c) != 0)
        return;

    if (fn_42e850(&g_00a37774[slot], 0x400, a, b, c) != 0)
        return;

    prim = slot * 0x10000 + 0x400;
    xy = ((a << 8) + (short)b) << 8;
    xy = xy + 0x40;
    fn_418b20(prim, xy, c);
}
