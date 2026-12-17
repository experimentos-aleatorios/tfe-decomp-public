/*
 * src/g30/t_471770.c -- Clean C reconstruction of 0x00471770 (36 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471770..0x004717a0 (TU 30, GAME), __fastcall(key).
 * - Semantics: Looks up key in 8-byte {key, text} table at g_004b8d88..g_004b9058;
 *   returns matching text pointer or "Unknown Error Code" (g_004b98a0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct ErrEntry471770 {
    int key;
    const char *text;
} ErrEntry471770;

extern ErrEntry471770 g_004b8d88[];
extern ErrEntry471770 g_004b9058[];
extern char g_004b98a0[];

const char *__fastcall t_471770(int key)
{
    int i;
    ErrEntry471770 *p;

    i = 0;
    p = g_004b8d88;
    goto test;
loop:
    p++;
    i++;
    if (p >= g_004b9058) {
        return g_004b98a0;
    }
test:
    if (key != p->key) {
        goto loop;
    }
    return g_004b8d88[i].text;
}
