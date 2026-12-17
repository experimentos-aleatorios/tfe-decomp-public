/*
 * src/g00/t_405170.c -- Clean C reconstruction of 0x00405170 (107 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00405170..0x004051e0 (TU 0, GAME).
 * - Semantics: Queries memory-card/region state via fn_41b210(0); selects a status code
 *   stored in g_004c6334 based on the result. For results 1 or 4, checks via fn_41b250 using
 *   the "BESCES-01285" string (g_004ad0e8): success (0) yields 5, failure yields 3.
 *   Result 16 yields 5; any other result yields 4. Then runs fn_403a90, fn_403b90, and
 *   fn_406450(g_004c6348).
 * - Globals: g_004c6334 (status), g_004c6348, g_004ad0e8 (string "BESCES-01285").
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_004c6334;
extern int g_004c6348;
extern char g_004ad0e8[];

extern unsigned char __fastcall fn_41b210(int);
extern unsigned char __fastcall fn_41b250(int, const char *);
extern void __fastcall fn_403a90(void);
extern void __fastcall fn_403b90(void);
extern void __fastcall fn_406450(int);

void __fastcall t_405170(void)
{
    unsigned char r = fn_41b210(0);

    switch (r) {
        case 1:
        case 4: {
            unsigned char ok = fn_41b250(0, g_004ad0e8);
            g_004c6334 = (ok == 0) ? 5 : 3;
            break;
        }
        case 16:
            g_004c6334 = 5;
            break;
        default:
            g_004c6334 = 4;
            break;
    }

    fn_403a90();
    fn_403b90();
    fn_406450(g_004c6348);
}
