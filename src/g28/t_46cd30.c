/*
 * probes/r_46cd30/cand.c -- Clean C reconstruction of 0x0046cd30 (194 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046cd30 (TU 28, GAME).
 * - Semantics: Resolves an input key code to a display-name string.
 *   First searches a 72-entry {key, name} table at 0x004b8468. If not
 *   found, returns a single-char string for alphanumeric keys, formats
 *   a joystick/gamepad button name into 0x007a01e8 for packed 0xFF-prefixed
 *   codes, or returns the default name at 0x004b846c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct KeyName {
    int key;
    char *name;
} KeyName;

extern KeyName g_004b8468[72];
extern char *g_004b86a8[];
extern char g_00a84660[2];
extern char g_007a01e8[];

extern char g_004b88ac[];
extern char g_004b88b4[];
extern char g_004b88bc[];
extern char g_004b88c0[];

extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);

char *__fastcall t_46cd30(int key)
{
    int i;
    int hi;
    int mid;
    int idx;
    char *dev;

    for (i = 0; i < 72; i++) {
        if (g_004b8468[i].key == key) {
            return g_004b8468[i].name;
        }
    }

    if ((key >= 'A' && key <= 'Z') || (key >= '0' && key <= '9')) {
        g_00a84660[0] = (char)key;
        g_00a84660[1] = 0;
        return g_00a84660;
    }

    if ((unsigned char)key == 0xFF) {
        mid = key;
        idx = key;
        key >>= 24;
        mid >>= 8;
        idx >>= 16;
        g_007a01e8[0] = 0;

        if ((char)key) {
            if (mid & 0x80) {
                dev = g_004b88c0;
            } else {
                dev = g_004b88bc;
            }
            fn_49c8f0(g_007a01e8, g_004b88b4, dev, (mid & 0x7F) + 1, (signed char)key);
        } else {
            if (mid & 0x80) {
                dev = g_004b88c0;
            } else {
                dev = g_004b88bc;
            }
            fn_49c8f0(g_007a01e8, g_004b88ac, dev, (mid & 0x7F) + 1, g_004b86a8[(signed char)idx]);
        }
        return g_007a01e8;
    }

    return g_004b8468[0].name;
}
