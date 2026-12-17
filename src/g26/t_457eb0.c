/*
 * probes/r_457eb0/READABLE.c -- Clean C reconstruction of 0x00457eb0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00457eb0..0x00457f10 (TU 26, GAME, 83 B code / 96 B span).
 * - Semantics: Iterates 24 slot entries; if a slot has a valid object with
 *   a non-null field at +0x100, calls fn_46b360 on it, clears the field,
 *   decrements g_005349f4, and clears the slot's g_00534928/g_00534988.
 *   Finally clears g_005349f0.
 * - Globals: g_00534928[24], g_00534988[24] (object ptrs), g_005349f0, g_005349f4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct SlotObj {
    char pad[0x100];
    void *field_100;
} SlotObj;

extern int g_00534928[24];
extern SlotObj *g_00534988[24];
extern int g_005349f0;
extern int g_005349f4;

extern void __fastcall fn_46b360(void *p);

void __fastcall t_457eb0(void)
{
    unsigned int i;
    for (i = 0; i < 24; i++) {
        SlotObj *obj = g_00534988[i];
        if (obj != 0 && obj->field_100 != 0) {
            fn_46b360(obj->field_100);
            g_00534988[i]->field_100 = 0;
            g_005349f4--;
            g_00534928[i] = 0;
            g_00534988[i] = 0;
        }
    }
    g_005349f0 = 0;
}
