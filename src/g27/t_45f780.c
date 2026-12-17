/*
 * probes/r_45f780/READABLE.c -- Clean C reconstruction of 0x0045f780
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045f780..0x0045f7b0 (47 B code / 48 B span, TU 27, GAME).
 * - Semantics: Iterates `count` entries of stride 0x84 starting at `self`,
 *   calling fn_45f720 on each entry. The entry count is stored at offset
 *   0x9ab0 in the container.
 * - Caller: 1 direct caller.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry84 {
    unsigned char data[0x84];
} Entry84;

typedef struct Container {
    Entry84 entries[1]; /* variable length, at offset 0 */
    unsigned char pad[0x9ab0 - 0x84];
    int count; /* 0x9ab0 */
} Container;

extern void __fastcall fn_45f720(void *p);

void __fastcall t_45f780(Container *self)
{
    int i;
    Entry84 *p;

    i = 0;
    if (self->count > 0) {
        p = self->entries;
        do {
            fn_45f720(p);
            i++;
            p++;
        } while (i < self->count);
    }
}
