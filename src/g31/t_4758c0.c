/*
 * probes/r_4758c0/cand.c -- Clean C reconstruction of 0x004758c0 (57 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004758c0 (TU 31, GAME).
 * - Semantics: Searches a 16-byte-entry table at g_00a81db8 (count g_00a81db4) for
 *   an entry whose range [start, start+size) contains (arg - g_00a81da8). Returns
 *   pointer to the matching entry, or NULL if not found.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Entry4758c0 {
    unsigned int start;
    unsigned int size;
    unsigned char pad8[8];
} Entry4758c0; /* sizeof == 0x10 */

extern unsigned int g_00a81da8;
extern unsigned int g_00a81db4;
extern Entry4758c0 *g_00a81db8;

Entry4758c0 *__fastcall t_4758c0(unsigned int arg)
{
    Entry4758c0 *p;
    unsigned int count;
    unsigned int i;

    p = g_00a81db8;
    arg -= g_00a81da8;
    count = g_00a81db4;
    i = 0;
    if (i < count) {
        do {
            unsigned int start = p->start;
            if (arg >= start) {
                unsigned int end = start + p->size;
                if (arg < end)
                    return p;
            }
            p++;
            i++;
        } while (i < count);
    }
    return 0;
}
