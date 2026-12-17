/*
 * probes/r_455030/READABLE.c -- Clean C reconstruction of 0x00455030 (45 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00455030..0x00455060 (TU 26, 45 B).
 * - Semantics: Walks a linked list of nodes whose next pointer is stored at the
 *   node address and may be tagged in the low 2 bits; end sentinel is 0x00FFFFFF.
 *   For each node, if the current pointer is 4-byte aligned, calls
 *   fn_455060(cur, arg). Then clears the low 2 tag bits, advances the byte pointer
 *   argument by 1, loads the next node pointer from *(unsigned int *)cur, and
 *   repeats until the sentinel.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

extern void __fastcall fn_455060(unsigned int node, unsigned int arg);

void __fastcall t_455030(unsigned int node, unsigned int arg)
{
    unsigned int cur;
    unsigned char *p;

    cur = node;
    p = (unsigned char *)arg;
    while (cur != 0x00FFFFFF) {
        if ((cur & 3) == 0) {
            fn_455060(cur, (unsigned int)p);
        }
        cur &= 0xFFFFFFFCu;
        p++;
        cur = *(unsigned int *)cur;
    }
}
