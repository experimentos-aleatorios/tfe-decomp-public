/*
 * src/g16/t_4323e0.c -- Clean C reconstruction of 0x004323e0 (87 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004323e0..0x00432440 (TU 16, GAME).
 * - Semantics: Looks up an entry via fn_42f0a0; if found and its key < g_00a371d0,
 *   notifies fn_4322a0 with the entry and returns it, otherwise notifies with NULL
 *   and returns NULL.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a371d0;

extern void *__fastcall fn_42f0a0(void *ecx, int *edx, int a2, int a3, int *a4);
extern void __fastcall fn_4322a0(void *ecx, void *edx, int a2);

void *__fastcall t_4323e0(void *this)
{
    int local0;
    int local1;
    void *result;

    result = fn_42f0a0(this, &local0, 0x42D8, 0, &local1);
    if (result != 0) {
        if (local0 < g_00a371d0) {
            fn_4322a0(this, result, 2);
        } else {
            result = 0;
            fn_4322a0(this, 0, 2);
        }
    } else {
        fn_4322a0(this, 0, 2);
    }
    return result;
}
