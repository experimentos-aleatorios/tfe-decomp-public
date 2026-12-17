/*
 * probes/r_46b620/READABLE.c -- Clean C reconstruction of 0x0046b620
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b620..0x00464d0 (45 B code + 3 B alignment).
 * - Semantics: decodes the first stack-passed argument (a command selector):
 *   0x10 and 0x111 accept the command and enable the global flag at 0x0079eec8;
 *   0x110 accepts the command without enabling the flag; all other values are
 *   rejected. Returns 1 for accepted commands, 0 for rejected ones.
 * - C form: a readable switch statement whose case layout the MSVC 5.0 SP3
 *   optimizer compiles into the original subtract/compare dispatch chain.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_0079eec8;

int __fastcall t_46b620(int a1, int a2, int a3, int command, int a5, int a6)
{
    switch (command) {
    case 0x10:
    case 0x111:
        g_0079eec8 = 1;
        return 1;
    case 0x110:
        return 1;
    default:
        return 0;
    }
}
