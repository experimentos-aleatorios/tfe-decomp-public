/*
 * probes/r_458060/cand.c -- Clean C reconstruction of 0x00458060 (240 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458060..0x00458150 (240 B, TU 26).
 * - Iterates 24 sound slots: checks state/object, handles bit 0x10 volume/pan
 *   update, then dispatches state 1/2/3.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
typedef struct SlotObj {
    char pad[0x100];
    void *field_100;
    int field_104;
    int field_108;
    int field_10c;
    int field_110;
} SlotObj;

typedef struct Sound {
    int field_00;
} Sound;

extern int g_00534928[24];
extern SlotObj *g_00534988[24];

extern void __fastcall fn_46b3c0(Sound *sound, void *param, int arg4);
extern void __fastcall fn_46b440(void *ecx, void *edx);
extern int __fastcall fn_46b4f0(void *this_);
extern void __fastcall fn_46b540(void *obj, int volume);
extern void __fastcall fn_46bca0(void *obj, int pan);

void __fastcall t_458060(void)
{
    int i;
    for (i = 0; i < 24; i++) {
        int state;
        state = g_00534928[i];
        if (state == 0) continue;
        if (g_00534988[i] == 0) continue;
        if (g_00534988[i]->field_100 == 0) continue;
        if (state & 0x10) {
            g_00534928[i] = state & ~0x10;
            fn_46b540(g_00534988[i]->field_100, g_00534988[i]->field_10c);
            fn_46bca0(g_00534988[i]->field_100, g_00534988[i]->field_110);
        }
        state = g_00534928[i];
        switch (state) {
        case 1:
            {
                int arg4;
                arg4 = (g_00534988[i]->field_108 == 0);
                fn_46b3c0((Sound *)g_00534988[i]->field_100, (void *)((Sound *)g_00534988[i]->field_100)->field_00, arg4);
                g_00534928[i] = 2;
            }
            break;
        case 2:
            if (g_00534988[i]->field_108 == 0) {
                int r;
                r = fn_46b4f0(g_00534988[i]->field_100);
                if (r == 0) {
                    g_00534928[i] = 0;
                }
            }
            break;
        case 3:
            fn_46b440(g_00534988[i]->field_100, (void *)0);
            g_00534928[i] = 0;
            break;
        }
    }
}