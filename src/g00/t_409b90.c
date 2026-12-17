/*
 * src/g00/t_409b90.c -- Clean C reconstruction of 0x00409b90 (34 B + 14 B align = 48 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00409b90..0x00409bc0 (TU 0, GAME).
 * - Semantics: If the byte at +0x30b differs from +0x30a on the struct pointed to by ECX,
 *   copy +0x30a into +0x30b and tail-call fn_409d20(ecx, zero-extended byte).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entity_409b90 {
    unsigned char pad[0x30a];
    unsigned char f30a;
    unsigned char f30b;
} Entity_409b90;

extern void __fastcall fn_409d20(Entity_409b90 *p, int v);

void __fastcall t_409b90(Entity_409b90 *p)
{
    if (p->f30b != p->f30a) {
        p->f30b = p->f30a;
        fn_409d20(p, p->f30b);
    }
}
