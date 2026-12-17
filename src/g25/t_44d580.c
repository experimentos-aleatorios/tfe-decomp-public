#include <stdio.h>
/*
 * cand.c -- Clean C reconstruction of 0x0044d580 (120 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d580..0x0044d600 (TU 25).
 * - Semantics: Clears bits in this->field_250 based on two mask arguments.
 *   If first mask overlaps, clears it and may call fn_418ae0 for a sound/event
 *   (pushed 0x3e8, edx=0x81, ecx=index) unless the table entry has bit 0x80 set.
 *   If second mask overlaps, clears it and may call fn_418ae0 (pushed 0, edx=0x24)
 *   if a table entry for the given index is non-null.
 * - Calling convention: __fastcall (this in ECX, second arg in EDX), callee-popped 0xC.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj44d580 {
    unsigned char pad0[0x250];
    unsigned int field_250;
} Obj44d580;

extern unsigned int *g_00a2fa00;
extern void *g_00a312e4[];
extern void __fastcall fn_418ae0(void *ctx, int a2, int a3);

void __fastcall t_44d580(Obj44d580 *self, int index, unsigned int mask1, int tableIndex, unsigned int mask2)
{
    unsigned int flags;

    flags = self->field_250;
    if (mask1 & flags) {
        self->field_250 &= ~mask1;
        if (!(g_00a2fa00[index * 9] & 0x8000)) {
            fn_418ae0((void *)index, 0x81, 0x3e8);
        }
    }

    flags = self->field_250;
    if (mask2 & flags) {
        int ti = tableIndex;
        self->field_250 &= ~mask2;
        if (g_00a312e4[ti] != 0) {
            fn_418ae0(g_00a312e4[ti], 0x24, 0);
        }
    }
}
