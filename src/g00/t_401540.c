/*
 * probes/r_401540/cand.c -- Clean C reconstruction of 0x00401540 (48 B).
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00401540..0x0040156f (TU 0), MSVC 5.0 SP3
 *   CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Semantics: initializes a 0x28-byte GPU command packet on the stack
 *   (command tag 3, two zero 16-bit coordinates) and submits it through the
 *   __fastcall pointer in ECX to fn_458210. Then calls fn_458150 with the
 *   fastcall arguments 0 and 0x00ffffff.
 * - Inputs/outputs: no parameters, no return value; no direct globals.
 *   Unlisted packet fields are left uninitialized, matching the target.
 * - HAL/port notes: both callees are ordinary COFF relocations; no IAT
 *   imports, strings, inline assembly, or absolute data addresses.
 */

typedef struct GpuPacket {
    int tag;                       /* +0x00 */
    short x;                       /* +0x04 */
    short y;                       /* +0x06 */
    unsigned char reserved08[32];  /* +0x08 */
} GpuPacket;                       /* sizeof == 0x28 */

extern void __fastcall fn_458210(GpuPacket *packet);
extern void __fastcall fn_458150(int first, int color);

void __fastcall t_401540(void)
{
    GpuPacket packet;

    packet.tag = 3;
    packet.x = 0;
    packet.y = 0;
    fn_458210(&packet);
    fn_458150(0, 0x00ffffff);
}
