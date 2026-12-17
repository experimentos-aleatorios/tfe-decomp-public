/*
 * src/g24/t_44a430.c -- Clean C reconstruction of 0x0044a430..0x0044a4c0 (144 B span).
 * PORT NOTES: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c), lawcheck CLEAN, PLANT OK.
 */
typedef struct Obj44A430 {
    char pad0[0x30];
    void *slots[48];
    short flags[48];
    char padF0[0x204 - 0xF0 - 96];
    int field_204;
    char pad208[0x2B6 - 0x208];
    short field_2b6;
} Obj44A430;

extern void __fastcall fn_40c380(void *ecx, void *edx, int *out);

int __fastcall t_44a430(Obj44A430 *obj, int idx, int idx2)
{
    int local[4];
    int threshold;
    void *slot;

    slot = obj->slots[idx];
    if (slot == 0)
        return 0;

    fn_40c380(obj, slot, local);

    threshold = (obj->field_204 + local[1]) >> 4;
    threshold += obj->field_2b6;

    if (idx == idx2) {
        if (threshold <= 0)
            return 0;
        obj->flags[idx2] &= ~1;
        return 1;
    }

    threshold += 0x20;
    if (threshold <= 0)
        return 0;

    if (obj->slots[idx2] != 0) {
        obj->flags[idx2] &= ~1;
        return 0;
    }

    obj->flags[idx2] |= 1;
    return 0;
}
