/*
 * probes/r_46d170/cand.c -- Clean C reconstruction of 0x0046d170 (168 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046d170..0x0046d218 (TU 28, GAME region).
 * - Semantics: __fastcall method on a char-buffer object (this in ECX).
 *   Clears buffer[0], calls fn_46d060 init. If buffer still empty, scans
 *   slots 0..255 via fn_4582e0/fn_46cd30 looking for the first slot whose
 *   name differs from "-NULL-". If found and index != 27, copies that name
 *   into the buffer.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern const char g_004b88a4[]; /* "-NULL-" */

extern void __fastcall fn_46d060(char *self);
extern int __fastcall fn_4582e0(int slot);
extern char *__fastcall fn_46cd30(int slot);

int __cdecl strcmp(const char *a, const char *b);
char *__cdecl strcpy(char *dst, const char *src);

void __fastcall t_46d170(char *self)
{
    int i;
    int cmp;
    char *name;

    self[0] = '\0';
    fn_46d060(self);
    if (self[0] != '\0')
        return;

    i = 0;
    cmp = 0;
    while (i < 256 && cmp == 0) {
        if (fn_4582e0((short)i)) {
            name = fn_46cd30(i);
            cmp = strcmp(g_004b88a4, name);
        }
        i++;
    }

    if (cmp == 0)
        return;

    i--;
    if (i == 27)
        return;

    strcpy(self, fn_46cd30(i));
}
