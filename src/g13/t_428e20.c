/*
 * probes/r_428e20/cand.c -- Clean C reconstruction of 0x00428e20 (84 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00428e20..0x00428e74 (TU 13, GAME).
 * - Semantics: Reads signed shorts from obj (+0x14,+0x16,+0x18), calls fn_4412f0
 *   with (0, -obj[10], obj[12], buf); on success computes packed coords and
 *   calls fn_418ae0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_418ae0(int c, int b, int a);
extern int __fastcall fn_4412f0(int zero, int negY, int x, short *out);

void __fastcall t_428e20(void *obj)
{
    short buf[8];
    short *p = (short *)obj;

    if (fn_4412f0(0, -p[10], p[12], buf)) {
        int a = (p[10] << 16) + p[12];
        int b = (p[11] << 16) + 0x100;
        int c = ((int)buf[2] << 16) + 0x10080;
        fn_418ae0(c, b, a);
    }
}
