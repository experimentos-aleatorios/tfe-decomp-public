/*
 * probes/r_401280/READABLE.c -- Clean C reconstruction of 0x00401280
 * (58 B code / 64 B span, TU 0).
 *
 * PORT NOTES:
 * - Semantics: builds a 0x28-byte GPU command packet on the stack (tag = 0x2c0,
 *   two 16-bit coordinates = 0, mode = 1) and submits it through the __fastcall
 *   pointer argument (ECX) to fn_458210. Then clears the pair of 32-bit state
 *   words at 0x00a70af0 and 0x00a70af4.
 * - Inputs/outputs: no parameters, no return value; the two state globals are
 *   the only direct data outputs. Unlisted packet fields are intentionally left
 *   uninitialized, exactly as in the target (only four fields are ever stored).
 * - Globals/structs: GpuPacket is a 0x28-byte stack record; g_00a70af0 and
 *   g_00a70af4 are the adjacent external state words.
 * - HAL/port notes: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under
 *   wibo 1.2.0. The callee and both absolute global addresses are ordinary COFF
 *   relocations (fn_458210, g_00a70af0, g_00a70af4); no inline asm or IAT use.
 * - Verification: RESULT PASS, built=64, differing=0, relocs=3; lawcheck
 *   --strict-code CLEAN; verify.py --plant PLANT OK.
 */

typedef struct GpuPacket {
    int tag;                       /* +0x00 */
    unsigned char reserved04[12];  /* +0x04 */
    short x;                       /* +0x10 */
    short y;                       /* +0x12 */
    int reserved14;                /* +0x14 */
    int mode;                      /* +0x18 */
    unsigned char reserved1c[12];  /* +0x1c */
} GpuPacket;                       /* sizeof == 0x28 */

extern int g_00a70af0;
extern int g_00a70af4;
extern void __fastcall fn_458210(GpuPacket *packet);

void __fastcall t_401280(void)
{
    GpuPacket packet;

    packet.tag = 0x2c0;
    packet.mode = 1;
    packet.x = 0;
    packet.y = 0;
    fn_458210(&packet);
    g_00a70af0 = 0;
    g_00a70af4 = 0;
}
