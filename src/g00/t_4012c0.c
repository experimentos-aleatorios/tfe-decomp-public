/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004012c0 (45 B code, 48 B span), TU 0.
 * - Semantics: calls fn_401330, then builds a 40-byte command packet on the stack
 *   (tag = 0x2c0, two 16-bit coordinates = 0, one 32-bit field = 0) and submits it
 *   to fn_458210 through the __fastcall pointer argument (ECX).
 * - Inputs/outputs: no parameters, no return value; no globals are touched directly.
 * - Struct: Packet is a 0x28-byte stack record; unlisted fields are intentionally
 *   left uninitialized because the target stores only these four fields.
 * - HAL/port: MSVC 5.0 SP3, /nologo /Gr /O2 /c, wibo 1.2.0; extern callees resolve
 *   to fn_401330 and fn_458210 relocations.
 */

typedef struct Packet {
    int tag;            /* +0x00 */
    unsigned char reserved04[12];
    short x;            /* +0x10 */
    short y;            /* +0x12 */
    int reserved14;     /* +0x14 */
    int flags;          /* +0x18 */
    unsigned char reserved1c[12];
} Packet; /* sizeof == 0x28 */

extern void __fastcall fn_401330(void);
extern void __fastcall fn_458210(Packet *packet);

void __fastcall t_4012c0(void)
{
    Packet packet;

    fn_401330();
    packet.tag = 0x2c0;
    packet.flags = 0;
    packet.x = 0;
    packet.y = 0;
    fn_458210(&packet);
}
