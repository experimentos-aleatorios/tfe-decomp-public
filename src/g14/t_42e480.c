/*
 * src/g14/t_42e480.c -- Clean C reconstruction of 0x0042e480 (60 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e480..0x0042e4c0 (TU 14, GAME).
 * - Semantics: initializes a 0x64-entry buffer at g_00a37440 via fn_457f10,
 *   populates a local S458210 descriptor {3, 0x3fff, 0x3fff}, passes it to
 *   fn_458210, and calls fn_458320(0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct S458210 {
    int field0;
    short field4;
    short field6;
    char pad[0x20];
} S458210;

extern unsigned char g_00a37440[];
extern int __fastcall fn_457f10(int a, void *b);
extern void __fastcall fn_458210(S458210 *p);
extern int __fastcall fn_458320(int a);

void __fastcall t_42e480(void)
{
    S458210 s;

    fn_457f10(0x64, g_00a37440);
    s.field0 = 3;
    s.field4 = 0x3fff;
    s.field6 = 0x3fff;
    fn_458210(&s);
    fn_458320(0);
}
