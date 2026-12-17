/*
 * probes/r_459b00/cand.c -- Clean C reconstruction of 0x00459b00 (100 B + 12 B pad = 112 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459b00..0x00459b70 (TU 26, GAME).
 * - Semantics: If current index g_00545968 != g_0054595c and g_00545960 is set,
 *   calls vfunc at +0x108 on g_005ea754, then vfunc at +0x104 with args from a
 *   12-byte struct array at g_00545898 indexed by g_0054595c and constant 0x10,
 *   calls fn_458b80, sets g_00510588 = 1, and updates g_00545968 = g_0054595c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Entry {
    int field0; /* +0x00, at 0x545898 */
    int field4; /* +0x04, at 0x54589c */
    int field8; /* +0x08 */
} Entry; /* sizeof == 12 */

typedef struct VObj {
    char pad[0x104];
    void (__fastcall *fn104)(int a1, int a2, int a3);
    void (__fastcall *fn108)(void *self);
} VObj;

extern int g_00545968;
extern int g_0054595c;
extern int g_00545960;
extern int g_00510588;
extern Entry g_00545898[];
extern VObj *g_005ea754;

extern void __fastcall fn_458b80(void);

void __fastcall t_459b00(void)
{
    int idx;

    if (g_00545968 == g_0054595c)
        return;
    if (g_00545960 == 0)
        return;

    g_005ea754->fn108(g_005ea754);

    idx = g_0054595c;
    g_005ea754->fn104(g_00545898[idx].field0, g_00545898[idx].field4, 0x10);

    fn_458b80();
    g_00510588 = 1;
    g_00545968 = g_0054595c;
}
