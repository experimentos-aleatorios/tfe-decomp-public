/*
 * probes/r_42d680/cand.c -- Clean C reconstruction of 0x0042d680 (57 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042d680..0x0042d6bf (TU 14, 57 B code / 64 B span).
 * - Semantics: Sums 32-bit words over a 4-byte-aligned range derived from
 *   [base+count, end), compares sum to expected; on mismatch calls
 *   fn_42ddb0 and returns 0, else returns count.
 * - Signature: __fastcall, ret $0x8 (2 stack args).
 *   ecx=count, edx=base, stack: end, expected.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_42ddb0(void);

int __fastcall t_42d680(int count, unsigned char *base, unsigned char *end, int expected)
{
    int n;
    unsigned char *p;
    int sum;

    n = (int)end;
    n = n - (int)base;
    p = base + count;
    n = n / 4;

    sum = 0;
    if (n != 0) {
        do {
            sum += *(int *)p;
            p += 4;
            n--;
        } while (n != 0);
    }

    if (sum != expected) {
        fn_42ddb0();
        count = 0;
    }

    return count;
}
