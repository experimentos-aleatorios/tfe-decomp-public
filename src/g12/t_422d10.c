/*
 * src/g00/t_422d10.c -- Clean C reconstruction of 0x00422d10 (59 B + 5 B align = 64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422d10..0x00422d4f (TU 12).
 * - Semantics: Calls fn_42afe0; if g_00a366ac != 0 and g_00a366a8 > 0, zeroes field0 and
 *   sets field2a to the index for each 0x48-byte record; then calls fn_42c140 and fn_42cf40.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Node {
    unsigned short field0;
    unsigned char pad0[0x28];
    unsigned short field2a;
    unsigned char pad1[0x48 - 0x2c];
} Node; /* sizeof == 0x48 */

extern void __fastcall fn_42afe0(void);
extern void __fastcall fn_42c140(void);
extern void __fastcall fn_42cf40(void);

extern Node *g_00a366ac;
extern int g_00a366a8;

void __fastcall t_422d10(void)
{
    Node *p;
    int i;

    fn_42afe0();

    p = g_00a366ac;
    if (p != 0) {
        i = 0;
        if (g_00a366a8 > 0) {
            do {
                p->field0 = 0;
                p->field2a = (unsigned short)i;
                ++i;
                ++p;
            } while (i < g_00a366a8);
        }
    }

    fn_42c140();
    fn_42cf40();
}
