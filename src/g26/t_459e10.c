/*
 * probes/r_459e10/READABLE.c -- Clean C reconstruction of 0x00459e10 (49 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459e10..0x00459e41 (TU 26, 1 direct caller).
 * - Caller-supplied fastcall context pointer is forwarded unchanged in ECX to
 *   fn_46cc80, which also receives pointers to two stack locals: a double
 *   threshold value and an int side-output. The function returns 1 if the
 *   filled double is greater than or equal to the global constant
 *   g_004aa2d8, and 0 otherwise.
 * - MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0:
 *   the three-argument fastcall leaves one pointer on the stack, matching the
 *   original instruction order (LEA EAX, LEA EDX, PUSH EAX, CALL).
 * - Verification: screen.py RESULT: PASS (built=64, differing=0),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern void __fastcall fn_46cc80(int *ctx, double *value, int *side);
extern const double g_004aa2d8;

int __fastcall t_459e10(int *ctx)
{
    int side;
    double value;

    fn_46cc80(ctx, &value, &side);
    if (value < g_004aa2d8) {
        return 0;
    }
    return 1;
}
