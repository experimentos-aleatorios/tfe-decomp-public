/*
 * probes/r_477d70/READABLE.c -- Clean C reconstruction of 0x00477d70 (97 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00477d70 (TU 31, GAME).
 * - Semantics: Increments a global counter, allocates/opens a resource via
 *   fn_47b4e0 using (self->field_14 + 0x24), calls fn_458340, then on failure
 *   (result < 0) accumulates self->field_18 into g_007a1880, clears the stored
 *   result, and returns 0; on success accumulates self->field_18 into
 *   g_007a1884 and returns the stored result.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj477d70 {
    int field_00;
    char pad_04[0x10];
    int field_14;
    int field_18;
} Obj477d70;

extern int g_006aebf4;
extern int g_007a1880;
extern int g_007a1884;

extern int __cdecl fn_47b4e0(int a, int b, int c, int d, int e, int f);
extern void __cdecl fn_458340(void);

int __fastcall t_477d70(Obj477d70 *self)
{
    int result;

    g_006aebf4++;
    result = fn_47b4e0(0, 0, 0, 0, self->field_14 + 0x24, 0);
    self->field_00 = result;
    fn_458340();

    if (self->field_00 < 0) {
        g_007a1880 += self->field_18;
        self->field_00 = 0;
        return 0;
    }

    g_007a1884 += self->field_18;
    return self->field_00;
}
