/*
 * probes/r_45c780/cand.c -- Clean C reconstruction of 0x0045c780 (124 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c780..0x0045c800 (TU 27, GAME).
 * - Signature: void __fastcall t_45c780(Obj45c800 *self, int edx, int arg4)
 *   (ret $0x4 => __fastcall with 1 stack arg)
 * - Semantics: checks cached object at self->field_30c; if its inner object's
 *   fields at +0x2c/+0x10 don't match (edx,arg4), calls fn_45c800 to release,
 *   then loads via fn_45c670, copies 0x38 bytes (0xE dwords) from inner to
 *   self+0x310, calls fn_45ee00 on that copy, and stores &self->field_310 back
 *   into (*self->field_30c).
 * - Globals: g_00a866fc (saved/restored around fn_45c670, cleared before call).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>
#pragma intrinsic(memcpy)

typedef struct Obj45c800 {
    char pad0[0x30c];
    void *field_30c;
    char field_310[0x0c];
    void *field_31c;
    unsigned int field_320;
} Obj45c800;

typedef struct Inner {
    char pad0[0x10];
    int field_10;
    char pad14[0x18];
    int field_2c;
} Inner;

typedef struct CacheEntry {
    Inner *inner;
} CacheEntry;

extern int g_00a866fc;
extern void __fastcall fn_45c800(Obj45c800 *self);
extern void *__fastcall fn_45c670(Obj45c800 *self, int edx, int arg4);
extern void __fastcall fn_45ee00(void *self);

void __fastcall t_45c780(Obj45c800 *self, int edx, int arg4)
{
    int saved;
    CacheEntry *entry;

    saved = g_00a866fc;
    entry = (CacheEntry *)self->field_30c;
    if (entry != 0) {
        Inner *inner = entry->inner;
        if (inner->field_2c != edx || inner->field_10 != arg4) {
            fn_45c800(self);
        } else {
            return;
        }
    }

    g_00a866fc = 0;
    self->field_30c = fn_45c670(self, edx, arg4);
    g_00a866fc = saved;

    entry = (CacheEntry *)self->field_30c;
    memcpy(&self->field_310, entry->inner, 0x38);
    fn_45ee00(entry->inner);
    ((CacheEntry *)self->field_30c)->inner = (Inner *)&self->field_310;
}
