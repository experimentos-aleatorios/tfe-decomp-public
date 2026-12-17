/*
 * READABLE.c -- Clean C reconstruction of 0x00464210 (41 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464210..0x00464239 (TU 28, GAME).
 * - Semantics: __fastcall method (this in ECX, index on stack). Returns the
 *   value pointer stored at entry[index]+0x8 when 0 <= index < this->count,
 *   otherwise returns NULL. Count is at this+0x3C8; entries are 0xEC bytes.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entry236 {
    char pad[0x8];
    void *value;              /* +0x08 */
    char tail[0xec - 0x0c];   /* total 0xec = 236 */
} Entry236;

typedef struct Container236 {
    Entry236 entries[1];      /* +0x00, variable-length array */
} Container236;

void *__fastcall t_464210(Container236 *self, int edx_dummy, int index)
{
    (void)edx_dummy;
    if (index >= 0 && index < *(int *)((char *)self + 0x3c8)) {
        return self->entries[index].value;
    }
    return 0;
}
