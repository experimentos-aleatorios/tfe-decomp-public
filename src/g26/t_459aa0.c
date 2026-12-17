/*
 * probes/r_459aa0/READABLE.c -- Clean C reconstruction of PC.EXE 0x00459aa0
 *                               (90 B code / 96 B span, TU 26, leaf)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459aa0..0x00459b00 (direct callers: 2).
 * - Signature: const char *__fastcall t_459aa0(int count, int index).
 * - Semantics: the count is clamped to [1,3] and the index to [0,count-1];
 *   the (count,index) pair then selects a quality label:
 *     count 1 -> "High"
 *     count 2 -> index 0 "Low", index 1 "High"
 *     count 3 -> index 0 "Low", index 1 "Medium", index 2 "High"
 *   any other pair yields NULL.
 * - Globals: string data at 0x004b5e30 ("Low"), 0x004b5e34 ("Medium") and
 *   0x004b5e3c ("High"), referenced through extern declarations.
 * - Compiler: MSVC 5.0 SP3 CL.EXE 11.00.7022 (/nologo /Gr /O2 /c) under
 *   wibo 1.2.0; verified byte-identical (90/90 B, 0 differing bytes).
 */
extern const char g_004b5e30[]; /* "Low" */
extern const char g_004b5e34[]; /* "Medium" */
extern const char g_004b5e3c[]; /* "High" */

const char *__fastcall t_459aa0(int count, int index)
{
    if (count < 1)
        count = 1;
    if (count > 3)
        count = 3;
    if (index < 0)
        index = 0;
    if (index > count - 1)
        index = count - 1;

    switch (count) {
    case 1:
        return g_004b5e3c;
    case 2:
        switch (index) {
        case 0:
            return g_004b5e30;
        case 1:
            return g_004b5e3c;
        default:
            break;
        }
        break;
    case 3:
        switch (index) {
        case 0:
            return g_004b5e30;
        case 1:
            return g_004b5e34;
        case 2:
            return g_004b5e3c;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return 0;
}
