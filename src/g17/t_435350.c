/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00435350..0x004353c0 (TU 17, 112 B code / 112 B span).
 * - Semantics: Counts matching 4-element table entries when (short)g_00a37238 == 2.
 *   Note: PC.EXE itself contains the redundant second branch (0x435399..0x4353ac).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
extern unsigned char g_00a37200[];
extern unsigned char g_00a37204[];
extern unsigned char g_00a37208[];
extern int g_00a37238;
extern unsigned char g_00a37246;

unsigned char __fastcall t_435350(void)
{
    unsigned char flag;
    unsigned int idx;
    unsigned char *p;
    int i;

    flag = 0;
    idx = g_00a37246;
    if (g_00a37204[idx] != 0) {
        return 0;
    }

    p = g_00a37204;
    i = 4;
    do {
        if ((short)g_00a37238 == 2) {
            unsigned char dl = p[-4];
            unsigned char bl = g_00a37200[idx];
            if (dl == bl && p[0] == g_00a37204[idx]) {
                flag++;
            } else if (dl == bl && p[0] == g_00a37204[idx]) {
                if (p[4] == g_00a37208[idx]) {
                    flag++;
                }
            }
        }
        p++;
        i--;
    } while (i != 0);

    return flag;
}
