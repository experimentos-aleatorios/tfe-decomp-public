/*
 * probes/r_422b50/cand.c -- Clean C reconstruction of 0x00422b50
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422b50..0x00422baf (95 B code / 96 B span, TU 12).
 * - Semantics: Sets up a draw/viewport entry: reads global flags at g_004b5c58,
 *   doubles width if flag 0x20000 set, calls fn_422a80(width,height,arg3),
 *   then stores width/color bytes into struct at arg (offsets 0x19-0x1b, 0x6a,
 *   0x11fb1-0x11fb3, 0x12002) and calls fn_422bb0().
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int *g_004b5c58;
extern void __fastcall fn_422a80(int width, int height, int arg3);
extern void __fastcall fn_422bb0(void);

void __fastcall t_422b50(int ecx, int edx, int unused0, int arg3, unsigned char c1, unsigned char c2, unsigned char c3, void *arg7)
{
    unsigned char *p;

    (void)unused0;

    if (*g_004b5c58 & 0x20000) {
        ecx += ecx;
    }

    fn_422a80(ecx, edx, arg3);

    p = (unsigned char *)arg7;
    *(short *)(p + 0x6a) = (short)edx;
    *(short *)(p + 0x12002) = (short)edx;
    p[0x19] = c1;
    p[0x1a] = c2;
    p[0x1b] = c3;
    p[0x11fb1] = c1;
    p[0x11fb2] = c2;
    p[0x11fb3] = c3;

    fn_422bb0();
}
