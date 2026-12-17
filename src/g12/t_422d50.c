/*
 * probes/r_422d50/cand.c -- Clean C reconstruction of 0x00422d50
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422d50..0x00422db1 (97 B code / 112 B span, TU 12).
 * - Semantics: Builds a temporary from global g_00a5c680 and fields of `self`,
 *   combines via fn_458810, then copies result back through fn_4585e0/fn_458630.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct T458630 {
    char pad0[0x14];
    int field14;
    int field18;
    int field1c;
} T458630;

typedef struct T422d50Self {
    char pad0[0x14];
    char field14[8];
    char field1c[0x0c];
} T422d50Self;

typedef struct TLocal28 {
    char data[0x20];
} TLocal28;

extern char g_00a5c680[];

extern void __fastcall fn_4585e0(void *p);
extern void __fastcall fn_458630(T458630 *p);
extern void __fastcall fn_458650(void *dst, void *src);
extern void __fastcall fn_458810(void *a, void *b, void *c);
extern void __fastcall fn_459280(void *a, void *b, void *c);

void __fastcall t_422d50(T422d50Self *self)
{
    int local04;
    T458630 local08;
    TLocal28 local28;

    fn_4585e0(g_00a5c680);
    fn_458630((T458630 *)g_00a5c680);
    fn_459280(self->field14, &local08.field14, &local04);
    fn_458650(self->field1c, &local28);
    fn_458810(g_00a5c680, &local28, &local08);
    fn_4585e0(&local08);
    fn_458630(&local08);
}
