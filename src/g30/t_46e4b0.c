/*
 * src/.../t_46e4b0.c -- Clean C reconstruction of PC.EXE 0x0046e4b0 (315 B code / 320 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046e4b0..0x0046e5ea (TU 30, direct callers: 1), exported as t_46e4b0.
 * - Semantics: one-time game start-up initialiser.
 *     * Calls fn_46d5b0(arg) (pre-init), then clears the flags at 0x00a841d8 / 0x00a8423c.
 *     * If the configuration header at 0x00a86160 exists, copies its +0x04/+0x08/+0x1C words into
 *       0x00a8415c / 0x00a84158 / 0x00a84484 and stores (g_00a86168 != 1) + 1 into 0x00a842b4;
 *       otherwise only 0x00a8415c is zeroed.
 *     * Selects the mode string in 0x00a842ac: g_0047dff7 normally, g_0047dfa0 when arg != 0.
 *     * Allocates four pools via fn_46d540: 0xD6D8 bytes -> 0x00a84148, twenty 0x9470 byte blocks
 *       -> the table at 0x00a841e0, and a 0x15CC byte block -> 0x00a84238; then reserves 0x9EB10
 *       bytes via fn_45e8c0 -> 0x00a83cf4 and runs fn_46e8c0().
 *     * Reads WIN.INI section "LIBSYS" key "COMPR" (default "FALSE") with GetProfileStringA and
 *       stores (strcmp(value, "FALSE") != 0) into 0x007a0334 (i.e. "COMPR" is not "FALSE").
 * - Inputs: arg (non-zero selects the alternate mode string), the global configuration header and
 *   g_00a86168; outputs: the globals listed above.
 * - Structs: ConfigHeader mirrors the record at 0x00a86160 (+0x04, +0x08, +0x1C words are read).
 * - Strings are referenced through extern const char arrays so .data stays byte-identical.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 315/315 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */
#include <windows.h>
#include <string.h>

/* Configuration header reached through the global pointer at 0x00a86160. */
typedef struct ConfigHeader {
    char pad00[4];
    int field04;  /* +0x04 */
    int field08;  /* +0x08 */
    char pad0C[0x10];
    int field1C;  /* +0x1C */
} ConfigHeader;

extern ConfigHeader *g_00a86160;
extern int g_00a841d8;
extern int g_00a8423c;
extern int g_00a8415c;
extern int g_00a84158;
extern int g_00a86168;
extern int g_00a84484;
extern int g_00a842b4;
extern const char *g_00a842ac;
extern void *g_00a84148;
extern void *g_00a841e0[20];
extern void *g_00a84238;
extern void *g_00a83cf4;
extern int g_007a0334;

extern const char g_004b6a48[];
extern const char g_004b8034[];
extern const char g_004b89ec[];
extern const char g_0047dff7[];
extern const char g_0047dfa0[];

extern void __fastcall fn_46d5b0(int arg);
extern void *__fastcall fn_46d540(int size, int flag);
extern void *__fastcall fn_45e8c0(int size);
extern void __fastcall fn_46e8c0(void);

void __fastcall t_46e4b0(int arg)
{
    char profile[256];
    ConfigHeader *cfg;
    int i;

    fn_46d5b0(arg);

    cfg = g_00a86160;
    g_00a841d8 = 0;
    g_00a8423c = 0;
    if (cfg != NULL) {
        g_00a8415c = cfg->field04;
        g_00a84158 = cfg->field08;
        g_00a84484 = cfg->field1C;
        g_00a842b4 = (g_00a86168 != 1) + 1;
    } else {
        g_00a8415c = 0;
    }

    g_00a842ac = g_0047dff7;
    if (arg) {
        g_00a842ac = g_0047dfa0;
    }

    g_00a84148 = fn_46d540(0xD6D8, 0);

    for (i = 0; i < 20; i++) {
        g_00a841e0[i] = fn_46d540(0x9470, 0);
    }

    g_00a84238 = fn_46d540(0x15CC, 1);
    g_00a83cf4 = fn_45e8c0(0x9EB10);
    fn_46e8c0();

    GetProfileStringA(g_004b6a48, g_004b89ec, g_004b8034, profile, 256);

    g_007a0334 = (strcmp(profile, g_004b8034) != 0);
}
