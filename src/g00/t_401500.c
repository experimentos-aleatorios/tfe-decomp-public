/*
 * probes/r_401500/cand.c -- Clean C reconstruction of 0x00401500
 * (56 B code / 64 B span, GAME TU 0).
 *
 * PORT NOTES:
 * - Semantics: resets the sound/voice subsystem (fn_457de0), then stops or
 *   reinitializes every voice in the 24-voice mask 0x00ffffff (fn_458150 with
 *   flags = 0). Finally builds a 0x28-byte hardware command packet on the stack:
 *   code = 3, x = y = 0x3fff, and submits it to fn_458210 through the
 *   __fastcall pointer argument (ECX).
 * - Inputs/outputs: no parameters and no return value. All direct effects are
 *   via the three extern callees; no globals are written from this function.
 * - Struct: GpuCommand is a 0x28-byte stack record with the tag at +0x00 and a
 *   signed 16-bit (x, y) pair at +0x04. Unlisted fields are left uninitialized,
 *   exactly as in the target (only three stores are emitted).
 * - HAL/port notes: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under
 *   wibo 1.2.0. The three callees are ordinary 32-bit relative COFF
 *   relocations; no IAT imports, inline asm, volatile, or register pins.
 */

typedef struct GpuCommand {
    int code;                      /* +0x00 */
    short x;                       /* +0x04 */
    short y;                       /* +0x06 */
    unsigned char reserved08[32];  /* +0x08 .. +0x27 */
} GpuCommand;                      /* sizeof == 0x28 */

extern void __fastcall fn_457de0(void);
extern void __fastcall fn_458150(int resetFlags, unsigned long voiceMask);
extern void __fastcall fn_458210(GpuCommand *command);

void __fastcall t_401500(void)
{
    GpuCommand command;

    fn_457de0();
    fn_458150(0, 0x00ffffffUL);
    command.code = 3;
    command.x = 0x3fff;
    command.y = 0x3fff;
    fn_458210(&command);
}
