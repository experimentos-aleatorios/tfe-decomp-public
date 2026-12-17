/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004853b0..0x004853f0 (55 B code / 64 B span)
 * - Semantics: Ensures self->obj (+0x14) is allocated via the vtable slot at
 *   +4 with size 0x1c, stores arg into obj->+0x14, and initializes three
 *   callback function pointers at obj->+0x08/+0x0C/+0x10.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj14 {
    char pad0[8];
    void *f8;   /* +0x08 */
    void *fC;   /* +0x0C */
    void *f10;  /* +0x10 */
    void *f14;  /* +0x14 */
} Obj14;

typedef struct This {
    char pad0[4];
    void **vptr; /* +0x04 */
    char pad8[12];
    Obj14 *obj;  /* +0x14 */
} This;

extern void fn_4853f0(void);
extern void fn_485420(void);
extern void fn_485470(void);

void __fastcall t_4853b0(This *self, void *arg)
{
    Obj14 *obj;

    obj = self->obj;
    if (obj == 0) {
        obj = ((Obj14 *(__fastcall *)(void *, int, int))*(self->vptr))(self, 0, 0x1c);
        self->obj = obj;
    }
    obj = self->obj;
    obj->f14 = arg;
    obj->f8 = (void *)fn_4853f0;
    obj->fC = (void *)fn_485420;
    obj->f10 = (void *)fn_485470;
}
