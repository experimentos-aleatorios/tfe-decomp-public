/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004642a0..0x00464360 (187 B code, 192 B span, TU 28)
 * - Semantics: Registers an entry into a 4-slot table (stride 0xEC) at self+8.
 *   Returns slot index on success, -1 on failure. Copies arg name via intrinsic
 *   strcpy, stores arg->field_0, arg ptr, clears slot flag, updates self->field_4
 *   if type == 1, and increments self->count.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>
#pragma intrinsic(memcpy, strcpy)

typedef struct Arg {
    int field_0;            /* +0x00 */
    char name[1];           /* +0x04 */
    char pad5[0xF3];
    int (*vfuncF8)(void);   /* +0xF8 */
} Arg;

typedef struct Slot {
    int type;               /* +0x00 (self+0x08) */
    char name[0x20];        /* +0x04 (self+0x0C) */
    Arg *arg;               /* +0x24 (self+0x2C) */
    char pad28[0xC0];       /* +0x28..0xE7 */
    int flag;               /* +0xE8 (self+0xF0) */
} Slot; /* sizeof == 0xEC */

typedef struct Obj {
    int field_0;            /* +0x00 */
    int field_4;            /* +0x04 */
    Slot slots[4];          /* +0x08..0x3B7 */
    char pad3B8[0x10];      /* +0x3B8..0x3C7 */
    int count;              /* +0x3C8 */
} Obj;

int __fastcall t_4642a0(Obj *self, void *unused_edx, Arg *arg)
{
    int idx;
    (void)unused_edx;

    if (arg == 0)
        return -1;

    idx = self->count;
    if (idx >= 4)
        return -1;

    if (arg->vfuncF8() == 0)
        return -1;

    strcpy(self->slots[idx].name, arg->name);

    self->slots[idx].type = arg->field_0;
    self->slots[idx].arg = arg;
    self->slots[idx].flag = 0;

    if (self->slots[idx].type == 1)
        self->field_4 = idx;

    self->count = self->count + 1;
    return idx;
}
