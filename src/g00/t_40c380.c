/*
 * probes/r_40c380/cand.c -- Clean C reconstruction of 0x0040c380 (103 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040c380..0x0040c3e7 (TU 0, GAME).
 * - __fastcall: ecx=this, edx=param2, stack param3 (ret $4).
 * - If param2 is NULL, zeroes param3[0..2].
 * - Otherwise checks global flags and a per-entity bitfield; dispatches to
 *   fn_40c200 (simple path) or fn_40be20 (full path).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int *g_004b5c58;
extern unsigned char g_00a5c7b4;

extern void __fastcall fn_40c200(void *ecx, void *edx, void *out);
extern void __fastcall fn_40be20(void *ecx, void *edx, void *out);

void __fastcall t_40c380(void *ecx, void *edx, int *out)
{
    void *v = *(void **)((char *)ecx + 0x20);

    if (edx == 0) {
        out[2] = 0;
        out[1] = 0;
        out[0] = 0;
        return;
    }

    if ((*g_004b5c58 & 0x40000) ||
        (g_00a5c7b4 & 0x50)) {
        fn_40be20(ecx, edx, out);
        return;
    }

    if (edx != v) {
        unsigned int w;
        w = *(unsigned short *)((char *)ecx + (unsigned int)*(unsigned char *)((char *)edx + 0x46) * 2 + 0xee);
        w = w & 0x1f00;
        if ((unsigned short)w != 0) {
            fn_40be20(ecx, edx, out);
            return;
        }
    }

    fn_40c200(v, edx, out);
}
