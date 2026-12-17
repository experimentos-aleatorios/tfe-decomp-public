/*
 * probes/r_464240/READABLE.c -- Clean C reconstruction of 0x00464240 (83 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464240..0x00464293 (TU 28, 83 B code, 16 B padding).
 * - Semantics: __fastcall(this, unused, index, dst). Validates index against
 *   count at +0x3C8; on success copies the NUL-terminated string selected from
 *   the fixed table at +0x0C (stride 0xEC) into dst and returns 1. An out-of-
 *   range index returns 0 without touching dst.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 83/83 B code, 0 differing bytes, lawcheck
 *   --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Obj464240 {
    char pad0[0x0C];
    char strings[1][0xEC];
    char pad1[0x3C8 - 0x0C - 0xEC];
    int count; /* +0x3C8 */
} Obj464240;

extern char *__cdecl strcpy(char *dst, const char *src);
#pragma intrinsic(strcpy)

int __fastcall t_464240(Obj464240 *self, void *unused, int index, char *dst)
{
    char *src;

    (void)unused;
    if (index < 0 || index >= self->count)
        return 0;

    src = self->strings[index];
    strcpy(dst, src);
    return 1;
}
