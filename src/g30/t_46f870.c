/*
 * probes/r_46f870/READABLE.c -- Clean C reconstruction of 0x0046f870
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046f870..0x0046f890 (33 B code, 48 B span incl. padding),
 *   TU 30 (GAME).
 * - Signature: void __fastcall t_46f870(char *p) (p in ECX).
 * - Semantics: Transforms a NUL-terminated string in place by passing each byte
 *   (sign-extended to int) through fn_49e360 (0x0049e360, cdecl) and storing the
 *   returned low byte back. Stops when a NUL byte is encountered.
 * - Callees: fn_49e360 (0x0049e360). No IAT imports, no string/data literals.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int __cdecl fn_49e360(int ch);

void __fastcall t_46f870(char *p)
{
    char c;

    c = *p;
    if (c == 0) {
        return;
    }
    do {
        *p = (char)fn_49e360((int)c);
        p++;
        c = *p;
    } while (c != 0);
}
