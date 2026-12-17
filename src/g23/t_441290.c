/*
 * probes/r_441290/cand.c -- Clean C reconstruction of 0x00441290
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00441290..0x004412e6 (86 B code / 96 B span, TU 23).
 * - Semantics: Sets an index on the object, looks up a table entry from
 *   g_00a2fa00 (stride 0x24), and either clears or computes a byte flag
 *   at +0x307 based on entry flags and a call to fn_40cb80.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[4];
    short flags;
    unsigned char padA[26];
} AnimInfo; /* sizeof == 0x24 */

typedef struct Obj441290 {
    unsigned char pad0[0x248];
    unsigned int field_248;
    unsigned int field_24c;
    unsigned char pad250[0x6c];
    unsigned short field_2bc;
    unsigned char pad2be[0x49];
    unsigned char field_307;
} Obj441290;

extern AnimInfo *g_00a2fa00;
extern int __fastcall fn_40cb80(unsigned int flags, int flag);

void __fastcall t_441290(Obj441290 *obj, int idx)
{
    AnimInfo *e;

    if (obj->field_24c & 0x20000)
        return;

    obj->field_2bc = (unsigned short)idx;
    e = &g_00a2fa00[idx];
    if (e->flags & 0x1000) {
        obj->field_307 = 0;
        return;
    }

    obj->field_307 = (unsigned char)fn_40cb80(e->field0, obj->field_248 & 0x10000);
}