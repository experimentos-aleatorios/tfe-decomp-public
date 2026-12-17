/*
 * probes/r_44a690/READABLE.c -- Clean C reconstruction of 0x0044a690
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044a690..0x0044a710 (124 B code + 4 B nop pad = 128 B).
 * - Semantics: Updates an entity's short state/timer field at +0x2b4 based on flags
 *   at +0x248, then writes three 16-bit values into a subobject at +0x20:
 *   +0x10 = -arg2, +0x14 = arg1, +0x12 = (entity+0x204 >> 4) + (short)(+0x2b4).
 * - Calling convention: __fastcall, ecx=this, edx=arg2, stack arg1 at [esp+4] (ret 4).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct SubObj {
    char pad0[0x10];
    short f10;
    short f12;
    short f14;
} SubObj;

typedef struct Entity {
    char pad0[0x20];
    SubObj *sub;
    char pad24[0x1E0];
    int f204;
    char pad208[0x40];
    int flags248;
    char pad24c[0x68];
    short f2b4;
} Entity;

void __fastcall t_44a690(Entity *self, int arg2, short arg1)
{
    int flags;

    flags = self->flags248;
    if ((flags & 0x200000) == 0) {
        if (flags & 0x20000) {
            short v = self->f2b4;
            if (v < 0x20) {
                self->f2b4 = v + 2;
            }
        } else {
            short v;
            self->f2b4 -= 4;
            v = self->f2b4;
            if (v < 0) {
                self->f2b4 = 0;
            }
        }
    }

    self->sub->f10 = (short)-arg2;
    self->sub->f14 = arg1;
    self->sub->f12 = (short)((self->f204 >> 4) + self->f2b4);
}