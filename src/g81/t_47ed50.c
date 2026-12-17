/*
 * PORT NOTES:
 * - Target: PC.EXE @ 0x0047ed50 (311 B code / 320 B span, GAME TU 81)
 * - Calling convention: __fastcall (void)
 * - Iterates i = 0 .. g_008d0f08 - 1 over 20-byte items in g_008adf00[i]:
 *   - Calls fn_47e1d0(0) if !g_00546ad4.
 *   - Sets blend/render state via fn_47e350 based on flags bits 0x3e and 0x14.
 *   - Sets texture/mode state via fn_47e450 and calls fn_477ff0(field_0) when
 *     field_0 != -255.
 *   - Emits triangle fan (j = 0 .. count - 3) from 60-byte entries in g_007bdf00
 *     into local Struct60 v[3] and calls fn_47e090(&v[0], &v[1], &v[2]).
 *   - Increments g_00510570.
 * - Matched byte-for-byte with MSVC 5.0 SP3 /Gr /O2 (`Struct60 v[3]` and reading
 *   flags before field_0 preserve stack layout and induction-variable base).
 */

typedef struct Item20 {
    int field_0;
    int flags;
    int field_8;
    int count;
    int base_idx;
} Item20;

typedef struct Struct60 {
    int data[15];
} Struct60;

extern int g_00510570;
extern int g_00546ad4;
extern int g_008d0f08;
extern Item20 g_008adf00[];
extern Struct60 g_007bdf00[];

extern void __stdcall fn_47e1d0(int a);
extern void __stdcall fn_47e350(int a, int b, int c, int d);
extern void __stdcall fn_47e450(int a, int b, int c, int d, int e);
extern int __fastcall fn_477ff0(int a);
extern void __stdcall fn_47e090(Struct60 *a, Struct60 *b, Struct60 *c);

void __fastcall t_47ed50(void)
{
    int i;
    Struct60 v[3];

    for (i = 0; i < g_008d0f08; i++) {
        int flags = g_008adf00[i].flags;
        int f0 = g_008adf00[i].field_0;
        int j;

        if (!g_00546ad4)
            fn_47e1d0(0);

        if (!(flags & 0x3e)) {
            fn_47e350(4, 0, 4, 0);
        } else if (!(flags & 0x14)) {
            fn_47e350(1, 5, 4, 0);
        } else {
            fn_47e350(1, 4, 4, 0);
        }

        if (f0 != -255) {
            fn_47e450(3, 1, 0, 1, 0);
            fn_477ff0(f0);
        } else {
            fn_47e450(1, 0, 0, 2, 0);
        }

        for (j = 0; j < g_008adf00[i].count - 2; j++) {
            v[0] = g_007bdf00[g_008adf00[i].base_idx];
            v[1] = g_007bdf00[g_008adf00[i].base_idx + j + 1];
            v[2] = g_007bdf00[g_008adf00[i].base_idx + j + 2];
            fn_47e090(&v[0], &v[1], &v[2]);
        }

        g_00510570++;
    }
}
