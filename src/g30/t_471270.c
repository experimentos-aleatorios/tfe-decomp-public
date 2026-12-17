/*
 * probes/r_471270/cand.c -- Clean C reconstruction of 0x00471270
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471270 (TU 30, 200 B code / 208 B span).
 * - Semantics: Reads `size` bytes from a file/stream into `dst` in 0x7D00-byte
 *   chunks via fn_4a4a90. Accumulates bytes read. After each full chunk, if
 *   three globals (g_00a892f8/fc/00) are all zero, calls fn_45d400 (pump/update).
 *   On read error (result < 0), reports "Cannot read file" (0x31) via fn_45b2b0.
 * - Returns total bytes read.
 */

extern int g_00a892f8;
extern int g_00a892fc;
extern int g_00a89300;
extern const char g_004b8d74[];

extern int __cdecl fn_4a4a90(void *stream, void *dst, int size);
extern void __cdecl fn_45b2b0(int code, const char *msg);
extern void __cdecl fn_45d400(void);

int __fastcall t_471270(void *stream, void *dst, unsigned int size)
{
    unsigned int total;
    unsigned char *p;
    unsigned int remaining;
    int n;
    unsigned int chunks;

    total = 0;
    p = (unsigned char *)dst;
    remaining = size;

    if (remaining > 0x7d00u) {
        chunks = (remaining - 1) / 0x7d00u;
        do {
            n = fn_4a4a90(stream, p, 0x7d00);
            if (n < 0) {
                fn_45b2b0(0x31, g_004b8d74);
            }
            total += (unsigned int)n;
            p += 0x7d00;
            remaining -= 0x7d00u;
            if (g_00a892fc == 0 && g_00a892f8 == 0 && g_00a89300 == 0) {
                fn_45d400();
            }
            chunks--;
        } while (chunks != 0);
    }

    remaining &= 0xffffu;
    n = fn_4a4a90(stream, p, (int)remaining);
    if (n < 0) {
        fn_45b2b0(0x31, g_004b8d74);
    }
    return (int)(total + (unsigned int)n);
}
