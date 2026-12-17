/*
 * probes/r_471340/READABLE.c -- Clean C reconstruction of 0x00471340
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471340..0x004713b4 (116 B code / 128 B span, TU 30).
 * - Semantics: Sends `count` units through callee 0x004a5fd0 in 0x7d00-byte
 *   chunks. For counts > 0x7d00 it computes full-chunk count as
 *   (count - 1) / 0x7d00, calls the callee for each 0x7d00 chunk while
 *   advancing src, then issues a final call with the low 16 bits of the
 *   remaining count. Returns 0x7d00 * full_chunks + remaining_count.
 * - Calling convention: __fastcall(dst/ecx, src/edx, stack=count).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef unsigned int u32;

extern void __cdecl fn_4a5fd0(void *dst, void *src, u32 count);

u32 __fastcall t_471340(void *dst, void *src, u32 count)
{
    void *d;
    void *s;
    u32 chunked;

    chunked = 0;
    d = dst;
    s = src;
    if (count > 0x7d00) {
        u32 n;
        u32 chunk_bytes;

        n = (count - 1) / 0x7d00;
        chunk_bytes = n * 0x7d00;
        do {
            fn_4a5fd0(d, s, 0x7d00);
            s = (char *)s + 0x7d00;
            count -= 0x7d00;
            n--;
        } while (n != 0);
        chunked = chunk_bytes;
    }

    fn_4a5fd0(d, s, count & 0xffff);
    return chunked + count;
}
