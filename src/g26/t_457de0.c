/*
 * src/g26/t_457de0.c -- Clean C reconstruction of 0x00457de0 (196 B code / 208 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00457de0..0x00457eb0 (TU 26, GAME).
 * - Semantics: Initializes sound/attenuation lookup table g_00524928[0x4000] using
 *   log((i - c0) * c1) * c2 * c2 (setting slot 0 to -9000 = 0xFFFFDCD8), releases
 *   all 24 active SlotObj entries in g_00534988[], zeroes g_00534928[], and clears g_005349f0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <math.h>

typedef struct SlotObj {
    char pad[0x100];
    void *field_100;
} SlotObj;

extern int g_00524928[];
extern int g_00534928[24];
extern SlotObj *g_00534988[24];
extern int g_005349f0;
extern int g_005349f4;

extern const double g_004aa290;
extern const double g_004aa298;
extern const double g_004aa2a0;

extern int __fastcall fn_457ce0(void);
extern void __fastcall fn_4579f0(void);
extern void __fastcall fn_46b360(void *p);
extern void __fastcall fn_46b440(void *ecx, void *edx);

void __fastcall t_457de0(void)
{
    unsigned int i;
    int *p;
    __int64 q;

    fn_457ce0();
    fn_4579f0();

    i = 0;
    p = g_00524928;
    do {
        q = (__int64)i;
        *p = (int)(g_004aa2a0 * (g_004aa2a0 * log(((double)q - g_004aa290) * g_004aa298)));
        p++;
        i++;
    } while (p < g_00524928 + 0x4000);

    g_00524928[0] = 0xffffdcd8;

        {
        unsigned int i = 0;
        do {
            SlotObj *s = g_00534988[i];
            if (s) {
                if (s->field_100) {
                    fn_46b440(s->field_100, 0);
                    fn_46b360(g_00534988[i]->field_100);
                    g_005349f4--;
                    g_00534988[i]->field_100 = 0;
                    g_00534988[i] = 0;
                }
            }
            g_00534928[i] = 0;
            i++;
        } while (i < 24);
    }

    g_005349f0 = 0;
}
