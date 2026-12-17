/*
 * probes/r_44c2e0/READABLE.c -- Clean C reconstruction of 0x0044c2e0 (53 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044c2e0..0x0044c320 (TU 24). Function is __fastcall thiscall on ecx.
 * - Semantics: load flags from *(this + 0x248) and child from *(this + 0x0C). If child is
 *   NULL, clear bit 8 (0x100) in flags248 and store back, return. If child is non-NULL and
 *   bit 8 is set, clear bit 8 in flags248, store back, then call fn_415290(child, 7).
 * - Globals/callees: calls extern fn_415290 (0x00415290). No IAT/imports/strings.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0, relocs=1), lawcheck CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Obj44c2e0 {
    unsigned char pad0[0x0c];
    struct Obj44c2e0 *child; /* +0x0c */
    unsigned char pad10[0x238];
    unsigned int flags248;   /* +0x248 */
} Obj44c2e0;

extern void __fastcall fn_415290(Obj44c2e0 *obj, int arg);

void __fastcall t_44c2e0(Obj44c2e0 *self)
{
    unsigned int flags;
    Obj44c2e0 *child;

    flags = self->flags248;
    child = self->child;
    if (child == 0) {
        flags &= ~0x100u;
        self->flags248 = flags;
        return;
    }
    if (flags & 0x100u) {
        flags &= ~0x100u;
        self->flags248 = flags;
        fn_415290(child, 7);
    }
}
