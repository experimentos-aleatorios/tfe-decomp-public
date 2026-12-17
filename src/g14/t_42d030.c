/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042d030..0x0042d0b0 (128 B, TU 14 / GAME)
 * - Semantics: Iterate over g_004c64a0 entries indexed via g_00a2d8c0 short table;
 *   for each AnimInfo, skip if field4 has 0x10000000 or if field0 has 0x20000 set
 *   without 0x10000; then dispatch fn_42cf80(idx,1) for mask==0x40001 and
 *   fn_42cf80(idx,2) for mask==0x100080 (mask = field0 & 0x140081).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct AnimInfo {
    unsigned int field0;
    unsigned int field4;
    unsigned char pad8[28];
} AnimInfo;

extern int g_004c64a0;
extern AnimInfo *g_00a2fa00;
extern unsigned short g_00a2d8c0[];

extern void __fastcall fn_42cf80(int idx, int arg);

void __fastcall t_42d030(void)
{
    int count;
    int i;
    unsigned short *p;

    count = g_004c64a0;
    i = 0;
    if ((unsigned int)count <= 0)
        return;

    p = g_00a2d8c0;
    do {
        int idx;
        AnimInfo *a;
        unsigned int v;

        idx = p[i];
        a = &g_00a2fa00[idx];
        if ((a->field4 & 0x10000000) == 0) {
            v = a->field0;
            if ((v & 0x20000) == 0 || (v & 0x10000) == 0) {
                v &= 0x140081;
                if (v == 0x40001) {
                    fn_42cf80(idx, 1);
                }
                if (v == 0x100080) {
                    fn_42cf80(idx, 2);
                }
            }
        }
        i++;
        count = g_004c64a0;
    } while ((unsigned int)i < (unsigned int)count);
}
