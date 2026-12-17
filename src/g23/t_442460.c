/*
 * probes/r_442460/READABLE.c -- Clean C reconstruction of 0x00442460
 *                              (69 B code + 11 B align pad = 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00442460..0x004424b0 (region GAME, TU 23).
 * - Signature: __fastcall, index passed in ECX.
 * - Semantics: idempotent "select table entry" routine.
 *     If the requested index differs from the cached active index
 *     (g_004c64a8), OR the current object (g_004b5c58) does not yet carry
 *     flag 0x08000000, then:
 *       1. latch the new index into g_004c64a8,
 *       2. hand the 16-byte slot g_004b5728[index] to fn_4424f0,
 *       3. set flag 0x08000000 on the object (pointer reloaded after call),
 *       4. copy g_004c6538 into the output latch g_00a69004.
 *     Otherwise the routine returns immediately (already-selected guard).
 * - Globals:
 *     g_004c64a8 : cached active index (int)
 *     g_004b5c58 : current object pointer (Obj*), +0x00 = flags
 *     g_004b5728 : 16-byte-stride slot table (TableSlot[])
 *     g_004c6538 : source value copied to output latch
 *     g_00a69004 : output latch receiving g_004c6538
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: built=80, target_code=69, target_span=80, differing=0,
 *   relocs=8; lawcheck --strict-code CLEAN; verify.py --plant PLANT OK.
 */

typedef struct Obj {
    unsigned int flags; /* +0x00 status flags */
} Obj; /* sizeof == 0x04 */

typedef struct TableSlot {
    unsigned char data[16];
} TableSlot; /* sizeof == 0x10 */

#define OBJ_FLAG_ACTIVE 0x08000000u

extern int g_004c64a8;
extern Obj *g_004b5c58;
extern TableSlot g_004b5728[];
extern int g_004c6538;
extern int g_00a69004;
extern void __fastcall fn_4424f0(TableSlot *slot);

void __fastcall t_442460(int index)
{
    if (g_004c64a8 != index || (g_004b5c58->flags & OBJ_FLAG_ACTIVE) == 0) {
        g_004c64a8 = index;
        fn_4424f0(&g_004b5728[index]);
        g_004b5c58->flags |= OBJ_FLAG_ACTIVE;
        g_00a69004 = g_004c6538;
    }
}
