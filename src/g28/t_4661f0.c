/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004661f0..0x00466200 (13 B code + 3 B nop align = 16 B span).
 * - Semantics: Loads sub-object pointer from this+0x5e8, then performs a virtual
 *   call through the sub-object's vtable at offset 0x28, passing the sub-object
 *   pointer as the sole argument.  Tail-call style (call + ret, no frame).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

struct SubObj;

typedef void (__stdcall *VFunc28)(struct SubObj *);

struct VTable {
    char pad[0x28];
    VFunc28 vfunc;
};

struct SubObj {
    const struct VTable *vtable;
};

struct ThisObj {
    char pad[0x5e8];
    struct SubObj *sub;
};

void __fastcall t_4661f0(struct ThisObj *this_)
{
    struct SubObj *s = this_->sub;
    s->vtable->vfunc(s);
}
