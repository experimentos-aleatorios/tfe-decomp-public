/*
 * src/g00/t_409860.c -- Clean C reconstruction of 0x00409860 (71 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00409860..0x004098b0 (TU 0, GAME).
 * - Semantics: __fastcall int t_409860(Entity *p, int x). If p->flag & 1 is clear returns 0.
 *   Else divides x by 1024 when p->thr <= 0x32, by 512 when p->mode == 5, else by 256
 *   (signed divide with rounding toward zero via cdq/and/add/sar).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entity_409860 {
    char pad0[0x248];
    unsigned char flag;
    char pad1[0x77];
    short thr;
    char pad2[0x43];
    unsigned char mode;
} Entity_409860;

int __fastcall t_409860(Entity_409860 *p, int x)
{
    if (p->flag & 1) {
        if (p->thr <= 0x32)
            return x / 1024;
        if (p->mode == 5)
            return x / 512;
        return x / 256;
    }
    return 0;
}
