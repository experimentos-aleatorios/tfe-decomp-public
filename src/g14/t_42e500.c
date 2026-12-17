/*
 * probes/r_42e500/READABLE.c -- Clean C reconstruction of 0x0042e500 (57 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e500..0x0042e538 (TU 14, GAME).
 * - Semantics: Builds a path string "%s\\VAG\\%s" into a 64-byte stack buffer using base dir
 *   "G:/MUSIC/5EME/WAV/" and (this+4)+0x20, then calls fn_457ae0 on it and stores the result
 *   into *this (field 0); returns 1.
 * - this (ecx, __fastcall): pointer to a struct with int field0 and char *field4.
 * - Callees: fn_49c8f0 (__cdecl sprintf-like), fn_457ae0 (__fastcall).
 * - Globals/strings: g_004ae620, g_004ae62c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj {
    int field0;
    char *field4;
} Obj;

extern const char g_004ae620[];
extern const char g_004ae62c[];

extern int __cdecl fn_49c8f0(char *dst, const char *fmt, ...);
extern int __fastcall fn_457ae0(char *path);

int __fastcall t_42e500(Obj *self)
{
    char buf[64];
    fn_49c8f0(buf, g_004ae620, g_004ae62c, self->field4 + 0x20);
    self->field0 = fn_457ae0(buf);
    return 1;
}
