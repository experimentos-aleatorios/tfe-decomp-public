/*
 * READABLE.c -- clean C reconstruction of PC.EXE VA 0x00470530 (8 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: mov eax,1; ret 0xe14; then 8 NOP bytes of alignment padding.
 * - Semantics: ignores the entire 0xe14-byte stdcall-style call frame and returns 1.
 * - The by-value struct argument models the callee-popped 0xe14-byte frame in C;
 *   (void)frame documents that no argument bytes are read.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B span, 0 differing bytes; lawcheck --strict-code CLEAN;
 *   verify.py --plant: PLANT OK.
 */

typedef struct Frame0xe14 {
    unsigned char bytes[0xe14];
} Frame0xe14;

int __fastcall t_470530(Frame0xe14 frame)
{
    (void)frame;
    return 1;
}
