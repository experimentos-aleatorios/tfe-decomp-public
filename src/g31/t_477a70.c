/*
 * probes/r_477a70/cand.c
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00477a70 (TU 31, GAME).
 * - __fastcall(index&0x1f in ecx, param in edx, x, y on stack), ret 0x8.
 * - Resolves object through g_004c6584 world table and dispatches vtable slot 8
 *   on obj->field18. Returns 0 on any lookup failure.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

typedef struct ObjClass {
    int (__fastcall *fn[9])(struct Obj18 *self, struct ObjClass *cls);
} ObjClass;

typedef struct Obj18 {
    ObjClass *cls;
} Obj18;

typedef struct Obj {
    char pad0[0x18];
    Obj18 *obj18;
} Obj;

typedef struct WorldSlot {
    int *ptr;
    int pad1;
    int pad2;
} WorldSlot;

typedef struct WorldTable {
    char pad0[8];
    WorldSlot slots[32];
} WorldTable;

extern WorldTable *g_004c6584;

int __fastcall t_477a70(int index, int param, int x, int y)
{
    int *base;
    int idx;
    int *sub;
    Obj *obj;
    Obj18 *p18;

    base = g_004c6584->slots[index & 0x1f].ptr;
    if (base == 0)
        return 0;

    idx = base[param + 0x9ab4 / 4];
    if (idx == -1)
        return 0;

    sub = base + idx * 33;
    idx = sub[(x >> 6) * 4 + (y >> 6) + 0x44 / 4];
    if (idx == -1)
        obj = 0;
    else
        obj = (Obj *)sub[idx];

    if (obj == 0)
        return 0;

    p18 = obj->obj18;
    if (p18 == 0)
        return 0;

    return p18->cls->fn[8](p18, p18->cls);
}
