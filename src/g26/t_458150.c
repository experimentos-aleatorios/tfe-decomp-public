/*
 * probes/r_458150/READABLE.c -- Clean C reconstruction of 0x00458150
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458150..0x004581b0 (88 B code / 96 B span, TU 26).
 * - Semantics: Iterates 24 slots; for each slot whose bit is set in `mask`
 *   and whose object pointer in g_00534988 is non-null, either marks the
 *   slot active (g_00534928[i]=1) when `enable==1`, or deactivates the
 *   object via fn_46b440(obj->field_100, 0) and clears the slot.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (96/96 B, 0 differing), lawcheck --strict-code CLEAN, verify --plant OK.
 */

typedef struct SlotObj {
    char pad[0x100];
    void *field_100;
} SlotObj;

extern SlotObj *g_00534988[24];
extern int g_00534928[24];
extern void __fastcall fn_46b440(void *arg, int param);

void __fastcall t_458150(int enable, unsigned int mask)
{
    unsigned int i;

    for (i = 0; i < 24; i++) {
        if ((mask >> i) & 1U) {
            SlotObj *obj = g_00534988[i];
            if (obj != 0) {
                if (enable == 1) {
                    g_00534928[i] = 1;
                } else {
                    fn_46b440(obj->field_100, 0);
                    g_00534928[i] = 0;
                }
            }
        }
    }
}
