/*
 * READABLE.c -- PC.EXE 0x00497ce0 (38 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497ce0..0x00497d10 (TU 101, GAME region).
 * - __fastcall method; ecx = This*.
 * - Reads This::obj (+0x20), then obj->vt (+0x14). Calls vt slot 3
 *   (offset 0x0C) as __fastcall(Obj*).
 * - On failure (returns 0): returns 0.
 * - On success: copies vt[0] and vt[1] into This::f0/f4, returns 1.
 * - Leaf aside from the indirect call; no globals, strings, or IAT imports.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj {
    char pad0[0x14];
    int *vt; /* +0x14: vtable-like dword array */
} Obj;

typedef struct This {
    int f0;           /* +0x00 */
    int f4;           /* +0x04 */
    char pad8[0x18];
    Obj *obj;         /* +0x20 */
} This;

int __fastcall t_497ce0(This *self)
{
    int *vt;

    vt = self->obj->vt;
    if (((int (__fastcall *)(Obj *))vt[3])(self->obj) == 0)
        return 0;

    self->f0 = vt[0];
    self->f4 = vt[1];
    return 1;
}
