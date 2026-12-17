/*
 * src/g00/t_40bd30.c -- Clean C reconstruction of 0x0040bd30 (89 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040bd30..0x0040bd90 (TU 0, GAME).
 * - Semantics: If o->p20 and o->p24 are non-null, calls fn_40d030(o->p24, 0), then for
 *   each of 0x30 slot items (skipping null and o->p20), copies a 6-byte saved vector
 *   from g_00a69160[i] into item->saved (+0x48/+0x4c), and calls fn_40d350(o, 0, 0, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Vec3sPacked {
    int xy;
    short z;
} Vec3sPacked; /* packed 6 bytes accessed as 4+2 */

typedef struct SlotItem {
    unsigned char pad[0x48];
    int xy;
    short z;
} SlotItem;

typedef struct Obj_40bd30 {
    unsigned char pad0[0x20];
    SlotItem *p20;
    void *p24;
    unsigned char pad28[0x8];
    SlotItem *slots[0x30];
} Obj_40bd30;

extern unsigned char g_00a69160[];
extern void __fastcall fn_40d030(void *p, int x);
extern void __fastcall fn_40d350(Obj_40bd30 *p, int x, int y, int z);

void __fastcall t_40bd30(Obj_40bd30 *o)
{
    unsigned char *g;
    SlotItem **sl;
    int n;
    if (!o->p20) return;
    if (!o->p24) return;
    fn_40d030(o->p24, 0);
    g = g_00a69160;
    sl = o->slots;
    n = 0x30;
    do {
        SlotItem *p = *sl;
        if (p && p != o->p20) {
            p->xy = *(int *)g;
            p->z = *(short *)(g + 4);
        }
        ++sl;
        g += 6;
    } while (--n);
    fn_40d350(o, 0, 0, 0);
}
