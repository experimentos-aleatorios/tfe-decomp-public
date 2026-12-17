/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004819d0 (TU 83)
 * - __fastcall(r=CL,g=DL,b=stack), ret 4.
 */
typedef struct G4819d0 {
    unsigned char pad0[0x2c];
    int field_2c;
} G4819d0;

extern G4819d0 *g_00a86160;

unsigned int __fastcall t_4819d0(unsigned char r, unsigned char g, unsigned char b)
{
    unsigned int rr;
    unsigned int gg;
    unsigned int bc;
    unsigned int v;

    if (g_00a86160->field_2c == 4) {
        rr = (unsigned int)r & 0xff;
        gg = (unsigned int)g & 0xff;
        rr &= 0xfffffff8;
        gg &= 0xfffffff8;
        rr <<= 7;
        gg <<= 2;
    } else {
        rr = (unsigned int)r & 0xff;
        gg = (unsigned int)g & 0xff;
        rr &= 0xfffffff8;
        gg &= 0xfffffffc;
        rr <<= 8;
        gg <<= 3;
    }
    bc = ((unsigned int)b & 0xff) >> 3;
    v = bc | gg | rr;
    v <<= 16;
    v |= bc;
    v |= gg;
    v |= rr;
    return v;
}