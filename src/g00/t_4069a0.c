/*
 * probes/r_4069a0/READABLE.c -- Clean C reconstruction of 0x004069a0 (1737 B code / 1744 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004069a0..0x00407070 (TU 0, GAME).
 * - Semantics: Top-level engine/startup initialization:
 *     1) Sets window title ("Fifth Element") and g_00546ad4 = 1.
 *     2) When g_00a866d4 == 0 (interactive driver/mode picker): initializes 640x480x16 video,
 *        enumerates DirectDraw/3D drivers (F1..F5), enumerates video modes for the chosen driver
 *        (F1..F8), opens the device, and applies the selected mode.
 *     3) Resolves install path, checks that game is not running directly from CD-ROM
 *        (g_00a866b0 == 10), scans CDROM1..CDROM5 for MAP0>Map0.001, configures CD/movie paths
 *        and 5element archive path.
 *     4) When g_00546acc == 0, initializes the primary and secondary keybinding tables at
 *        g_00a6a320[0..29] and g_00a6a6a0[0..29], then calls fn_406710() and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 1744/1744 B span, 1737 B code, 0 differing bytes, 148 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct ModeEntry {
    int w;
    int h;
    int bpp;
} ModeEntry;

extern int g_00546ad4;
extern int g_00546acc;
extern int g_00a866d4;
extern int g_00a866c8;
extern int g_00a86160[];
extern int g_00a8646c;
extern int g_00a866b0;
extern char g_00a86756[];
extern char g_00a864b0[];
extern char g_00a865b0[];
extern char g_00a6a5a0[];
extern char g_00a6a4a0[];
extern char g_00a6a3a0[];
extern int g_00a6a320[];
extern int g_00a6a6a0[];

extern const char g_004ae8c4[]; /* "%s>5element" */
extern const char g_004ae8d0[]; /* "CDROM%d:>movies>" */
extern const char g_004ae8e4[]; /* "CDROM%d:>" */
extern const char g_004ae8f0[]; /* "MAP0>Map0.001" */
extern const char g_004ae900[]; /* "Please insert CD-ROM and try again." */
extern const char g_004ae924[]; /* "CDROM%d:>MAP0>Map0.001" */
extern const char g_004ae93c[]; /* "The game cannot be run from the CD-ROM." */
extern const char g_004ae964[]; /* "%s\\%s" */
extern const char g_004ae96c[]; /* "%s" */
extern const char g_004ae970[]; /* "F%ld %d x %d %d" */
extern const char g_004ae980[]; /* "F%ld %s" */
extern const char g_004ae988[]; /* "5th Element Release Mode" */
extern const char g_004ae9a4[]; /* "Fifth Element" */

extern int __fastcall fn_45d620(const char *text);
extern int __fastcall fn_45c950(void *self, int width, int height, int bpp, int mode);
extern int __fastcall fn_459e80(int *outp);
extern int __fastcall fn_459e90(int *outp);
extern int __fastcall fn_459ed0(int index, char *dst);
extern void __fastcall fn_459f00(int dev, ModeEntry *entries, int *outCount, int maxCount);
extern int __fastcall fn_459ea0(int dev);
extern void __fastcall fn_459f20(int w, int h, int bpp);
extern int __fastcall fn_45c4d0(int ecx, int edx, const char *str, int x, int y, int z);
extern int __fastcall fn_4582e0(int key);
extern int __fastcall fn_45bb10(const char *text);
extern int __fastcall fn_45bc90(const char *text);
extern int __cdecl fn_45b2b0(int a1, const char *msg, ...);
extern int __fastcall fn_45af10(const char *path);
extern void __fastcall fn_45a450(char *src);
extern int __fastcall fn_459e50(const char *src);
extern void __fastcall fn_406710(void);

extern int __cdecl sprintf(char *, const char *, ...);
extern void __cdecl exit(int);

int __fastcall t_4069a0(void)
{
    ModeEntry modes[64];
    char mapBuf[256];
    char cdBuf[256];
    char textBuf[128];
    char driverName[32];
    int flag;
    int iter;
    int count;

    flag = 1;
    g_00546ad4 = 1;
    fn_45d620(g_004ae9a4);

    if (g_00a866d4 == 0) {
        int hasDriver;
        int dev;
        int selected;
        int i;

        if (g_00a866c8 != 0)
            fn_45c950(g_00a86160, 0x280, 0x1e0, 0x10, 0x101);
        else
            fn_45c950(g_00a86160, 0x280, 0x1e0, 0x10, 1);
        hasDriver = fn_459e80(&iter);
        count = 1;
        fn_45c4d0(g_00a8646c, g_00a86160[0], g_004ae988, 0xfa, 5, 0);
        if (hasDriver != 0) {
            do {
                fn_459ed0(iter, driverName);
                sprintf(textBuf, g_004ae980, count, driverName);
                fn_45c4d0(g_00a8646c, g_00a86160[0], textBuf, 10, count * 16 + 0x14, 0);
                count++;
            } while (fn_459e90(&iter) != 0);
        }

        selected = 0;
        while (fn_4582e0(0x1b) == 0 && selected == 0) {
            if (fn_4582e0(0x70) != 0 && count > 0) {
                dev = 0;
                selected = 1;
            }
            if (fn_4582e0(0x71) != 0 && count > 1) {
                dev = 1;
                selected = 1;
            }
            if (fn_4582e0(0x72) != 0 && count > 2) {
                dev = 2;
                selected = 1;
            }
            if (fn_4582e0(0x73) != 0 && count > 3) {
                dev = 3;
                selected = 1;
            }
            if (fn_4582e0(0x74) != 0 && count > 4) {
                dev = 4;
                selected = 1;
            }
        }
        if (selected == 0)
            return 0;

        while (fn_4582e0(0x70) || fn_4582e0(0x71) || fn_4582e0(0x72) || fn_4582e0(0x73) || fn_4582e0(0x74))
            ;

        fn_459f00(dev, modes, &count, 0x40);
        i = 0;
        if (count > 0) {
            ModeEntry *m = modes;
            int y = 0x24;
            do {
                i++;
                sprintf(textBuf, g_004ae970, i, m->w, m->h, m->bpp);
                fn_45c4d0(g_00a8646c, g_00a86160[0], textBuf, 400, y, 0);
                m++;
                y += 16;
            } while (i < count);
        }

        {
            int modeSel = 0;
            while (fn_4582e0(0x1b) == 0 && modeSel == 0) {
                if (fn_4582e0(0x70) != 0) {
                    i = 0;
                    modeSel = 1;
                }
                if (fn_4582e0(0x71) != 0) {
                    i = 1;
                    modeSel = 1;
                }
                if (fn_4582e0(0x72) != 0) {
                    i = 2;
                    modeSel = 1;
                }
                if (fn_4582e0(0x73) != 0) {
                    i = 3;
                    modeSel = 1;
                }
                if (fn_4582e0(0x74) != 0) {
                    i = 4;
                    modeSel = 1;
                }
                if (fn_4582e0(0x75) != 0) {
                    i = 5;
                    modeSel = 1;
                }
                if (fn_4582e0(0x76) != 0) {
                    i = 6;
                    modeSel = 1;
                }
                if (fn_4582e0(0x77) != 0) {
                    i = 7;
                    modeSel = 1;
                }
            }
            if (modeSel == 0)
                return 0;
        }

        if (fn_459ea0(dev) == 0)
            return 0;

        fn_459f20(modes[i].w, modes[i].h, modes[i].bpp);
    }

    fn_45bb10(g_00a86756);
    sprintf(g_00a6a5a0, g_004ae96c, g_00a86756);
    sprintf(g_00a6a4a0, g_004ae964, g_00a865b0, g_00a864b0);
    fn_45bc90(g_00a6a4a0);
    if (g_00a866b0 != 10) {
        fn_45b2b0(0, g_004ae93c);
        exit(0);
    }

    for (count = 0; count < 5; count++) {
        sprintf(mapBuf, g_004ae924, count + 1);
        if (fn_45af10(mapBuf) != 0) {
            flag = 0;
            break;
        }
    }
    if (flag != 0) {
        fn_45b2b0(0, g_004ae900);
        exit(0);
    }

    if (fn_45af10(g_004ae8f0) == 0) {
        sprintf(cdBuf, g_004ae8e4, count + 1);
        fn_45bb10(cdBuf);
    }
    sprintf(cdBuf, g_004ae8d0, count + 1);
    fn_45a450(cdBuf);
    sprintf(g_00a6a3a0, g_004ae8c4, g_00a6a4a0);
    fn_459e50(g_00a6a3a0);

    if (g_00546acc == 0) {
        g_00a6a6a0[0] = g_00a6a320[0] = 0xa0;
        g_00a6a6a0[12] = 0x26;
        g_00a6a6a0[1] = g_00a6a320[1] = 0xa2;
        g_00a6a6a0[13] = 0x28;
        g_00a6a6a0[2] = g_00a6a320[2] = 0x0d;
        g_00a6a6a0[14] = 0x25;
        g_00a6a6a0[3] = g_00a6a320[3] = 0x51;
        g_00a6a6a0[15] = 0x27;
        g_00a6a6a0[5] = g_00a6a320[5] = 0x65;
        g_00a6a320[12] = 0x200ff;
        g_00a6a6a0[4] = g_00a6a320[4] = 0x53;
        g_00a6a320[13] = 0x300ff;
        g_00a6a6a0[6] = g_00a6a320[6] = 0x35;
        g_00a6a320[14] = 0xff;
        g_00a6a6a0[7] = g_00a6a320[7] = 0x09;
        g_00a6a320[15] = 0x100ff;
        g_00a6a6a0[8] = g_00a6a320[8] = 0x57;
        g_00a6a6a0[9] = g_00a6a320[9] = 0x20;
        g_00a6a6a0[10] = g_00a6a320[10] = 0x67;
        g_00a6a6a0[11] = g_00a6a320[11] = 0x69;
        g_00a6a6a0[16] = g_00a6a320[16] = 0x60;
        g_00a6a6a0[17] = g_00a6a320[17] = 0xa4;
        g_00a6a6a0[18] = g_00a6a320[18] = 0x6e;
        g_00a6a6a0[19] = g_00a6a320[19] = 0x68;
        g_00a6a6a0[20] = g_00a6a320[20] = 0x62;
        g_00a6a6a0[22] = g_00a6a320[22] = 0x66;
        g_00a6a6a0[21] = g_00a6a320[21] = 0x64;
        g_00a6a6a0[23] = g_00a6a320[23] = 0x6b;
        g_00a6a6a0[24] = g_00a6a320[24] = 0x31;
        g_00a6a6a0[25] = g_00a6a320[25] = 0x32;
        g_00a6a6a0[26] = g_00a6a320[26] = 0x33;
        g_00a6a6a0[27] = g_00a6a320[27] = 0x34;
        g_00a6a6a0[28] = g_00a6a320[28] = 0x7a;
        g_00a6a6a0[29] = g_00a6a320[29] = 0x7b;
    }

    fn_406710();
    return 1;
}
