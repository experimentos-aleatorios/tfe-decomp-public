/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004853f0 (33 B code, TU 83, GAME).
 * - Semantics: Allocates a 0x1000-byte buffer through a vtable call on this+0x04,
 *   then stores the returned pointer and size into the buffer descriptor at this+0x14.
 * - Inputs: ecx = this (__fastcall). Calls vfunc0(this, 1, 0x1000).
 * - Outputs: descriptor->buf = descriptor->cur = ret; descriptor->size = 0x1000.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 33/33 B code, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct BufDesc {
    void *cur;          /* +0x00 */
    int size;           /* +0x04 */
    char pad8[0x10];    /* +0x08..+0x17 */
    void *buf;          /* +0x18 */
} BufDesc;

typedef struct This4853f0 {
    char pad0[4];       /* +0x00 */
    void **vptr;        /* +0x04 */
    char pad8[0x0C];    /* +0x08..+0x13 */
    BufDesc *desc;      /* +0x14 */
} This4853f0;

typedef void *(__fastcall *VFn0)(void *self, int a2, int size);

void __fastcall t_4853f0(This4853f0 *self)
{
    void **vptr;
    BufDesc *desc;
    void *buf;

    vptr = self->vptr;
    desc = self->desc;
    buf = ((VFn0)*vptr)(self, 1, 0x1000);
    desc->buf = buf;
    desc->cur = buf;
    desc->size = 0x1000;
}
