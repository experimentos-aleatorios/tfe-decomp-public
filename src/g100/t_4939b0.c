/*
 * probes/r_4939b0/cand.c -- Clean C reconstruction of 0x004939b0 (67 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004939b0 (TU 100, GAME).
 * - Semantics: If len <= 0xFFFD, calls fn_493a40(self), fn_493a60(self, len+2),
 *   then loops len bytes from src calling fn_493a00(self, byte).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_493a40(void *self);
extern void __fastcall fn_493a60(void *self, unsigned int n);
extern void __fastcall fn_493a00(void *self, unsigned int b);

void __fastcall t_4939b0(void *self, void *unused, const unsigned char *src, unsigned int len)
{
    (void)unused;
    if (len <= 0xFFFDu) {
        unsigned int n;

        fn_493a40(self);
        fn_493a60(self, len + 2);

        n = len;
        len--;
        if (n != 0) {
            unsigned int count;
            count = len + 1;
            do {
                fn_493a00(self, *src);
                src++;
                count--;
            } while (count != 0);
        }
    }
}
