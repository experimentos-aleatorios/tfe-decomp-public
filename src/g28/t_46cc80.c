/*
 * probes/r_46cc80/READABLE.c -- Clean C reconstruction of 0x0046cc80 (141 B code / 144 B span, TU 28)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046cc80..0x0046cd10 (TU 28, GAME).
 * - Semantics: Decodes packed input descriptor `param` into `*out` and `*flag`.
 *   If `(unsigned char)param != 0xFF`, reads key state via fn_4582e0() into `*out`.
 *   Otherwise extracts flag bit 15, index bits 8..14, and sub-fields from bytes 2..3,
 *   dispatching to fn_46cc70 or fn_46cc50.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B exact match, 0 differing bytes, 3/3 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern int __fastcall fn_4582e0(void);
extern double __fastcall fn_46cc50(int a, int b);
extern int __fastcall fn_46cc70(int a, int b);

void __fastcall t_46cc80(int param, double *out, int *flag)
{
    *out = 0.0;
    *flag = 0;

    if ((unsigned char)param != 0xFF) {
        *out = (double)(unsigned int)fn_4582e0();
    } else {
        unsigned int idx;
        unsigned int b3;
        unsigned int b2;

        *flag = ((unsigned int)param >> 15) & 1;
        idx = ((int)param >> 8) & 0x7F;
        b3 = (param >> 24) & 0xFF;
        b2 = (param >> 16) & 0xFF;
        if (b3 != 0) {
            *out = (double)fn_46cc70((int)b3 - 1, (int)idx);
        } else {
            *out = fn_46cc50((int)b2, (int)idx);
        }
    }
}
