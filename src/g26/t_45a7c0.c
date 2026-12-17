/*
 * probes/r_45a7c0/READABLE.c -- Clean C reconstruction of 0x0045a7c0 (907 B code / 912 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a7c0..0x0045ab50 (TU 26, GAME, 907 B code / 912 B span).
 * - Semantics: Loads saved engine configuration ("VideoMode": Mode/Gamma/Detail,
 *   "Sound": Music/Effect, "Control": Selection/Joystick/Keyboard) via config helpers,
 *   matches the saved "%dx%d" mode against enumerated video modes, writes back the
 *   previous mode name, applies gamma/detail/volumes/input calibration blobs, and
 *   returns 1 on success (or 0 if disabled/mode lookup fails).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 912/912 B span, 0 differing bytes, 56 relocs, lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

#include <string.h>

#pragma intrinsic(strcmp, strlen, memcpy)

typedef struct ModeInfo {
    int width;
    int height;
    int bpp;
} ModeInfo;

typedef struct VideoHost {
    unsigned char pad[0xf4];
    int detailCount;
} VideoHost;

extern const char g_004b5ff8[]; /* "VideoMode" */
extern const char g_004b6010[]; /* "Mode" */
extern const char g_004b6018[]; /* "Gamma" */
extern const char g_004b6020[]; /* "Detail" */
extern const char g_004b6028[]; /* "Sound" */
extern const char g_004b6030[]; /* "Music" */
extern const char g_004b6038[]; /* "Effect" */
extern const char g_004b6088[]; /* "Control" */
extern const char g_004b6090[]; /* "Selection" */
extern const char g_004b60a0[]; /* "Joystick" */
extern const char g_004b60b0[]; /* "Keyboard" */
extern const char g_004b60d0[]; /* "%dx%d" */

extern int g_004c63ac;
extern const char g_00546a48[];
extern int g_00546acc;
extern int g_00546ae0;
extern void *g_00546af4;
extern VideoHost *g_005ea754;
extern int g_00a6a320[];
extern int g_00a6a6a0[];

extern const char *__fastcall fn_459aa0(int count, int index);
extern void __fastcall fn_459c50(short value);
extern int __fastcall fn_459f00(void *ctx, ModeInfo *modes, int *count, int maxCount);
extern void __fastcall fn_459f40(void *context, int value);
extern void __fastcall fn_459f80(short v);
extern void __fastcall fn_45a170(short value);
extern void __fastcall fn_45a1c0(short val);
extern int __fastcall fn_46f4d0(const char *name);
extern int __fastcall fn_46f560(void);
extern void __fastcall fn_46f5b0(const char *name);
extern int __fastcall fn_46f6b0(void);
extern int __fastcall fn_46f780(const char *name, const void *data, unsigned int cbData, unsigned int type);
extern int __fastcall fn_46f7e0(const char *name, void *buf, unsigned int *size);
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);

int __fastcall t_45a7c0(void)
{
    unsigned int size;
    int count;
    char fmtBuf[128];
    char strBuf[128];
    ModeInfo modes[16];
    unsigned char dataBuf[1024];
    int found = -1;
    int i;
    int prev;

    if (g_00546ae0 == 0) {
        return 0;
    }

    fn_46f4d0(g_00546a48);
    fn_46f5b0(g_004b5ff8);

    if (fn_46f7e0(g_004b6010, strBuf, &size) == 0) {
        fn_46f6b0();
        fn_46f560();
        return 0;
    }

    if (fn_459f00(g_00546af4, modes, &count, 16) == 0) {
        fn_46f6b0();
        fn_46f560();
        return 0;
    }

    if (size != 0) {
        for (i = 0; i < count; i++) {
            fn_49c8f0(fmtBuf, g_004b60d0, modes[i].width, modes[i].height);
            if (strcmp(strBuf, fmtBuf) == 0) {
                found = i;
                break;
            }
        }
    }

    if (found == -1) {
        fn_46f6b0();
        fn_46f560();
        return 0;
    }

    prev = found - 1;
    if (prev < 0) {
        prev = count - 1;
    }
    fn_49c8f0(fmtBuf, g_004b60d0, modes[prev].width, modes[prev].height);
    fn_46f780(g_004b6010, fmtBuf, strlen(fmtBuf), 1);
    fn_459f40(g_00546af4, found);

    if (fn_46f7e0(g_004b6018, dataBuf, &size) != 0 && size == 1) {
        fn_459f80((short)dataBuf[0]);
    }

    if (fn_46f7e0(g_004b6020, strBuf, &size) != 0 && size != 0) {
        for (i = 0; i < g_005ea754->detailCount; i++) {
            if (strcmp(strBuf, fn_459aa0(g_005ea754->detailCount, i)) == 0) {
                fn_459c50((short)i);
                break;
            }
        }
    }

    fn_46f6b0();
    fn_46f5b0(g_004b6028);

    if (fn_46f7e0(g_004b6030, dataBuf, &size) != 0 && size == 1) {
        fn_45a1c0((short)dataBuf[0]);
    }

    if (fn_46f7e0(g_004b6038, dataBuf, &size) != 0 && size == 1) {
        fn_45a170((short)dataBuf[0]);
    }

    fn_46f6b0();
    fn_46f5b0(g_004b6088);

    if (fn_46f7e0(g_004b6090, dataBuf, &size) != 0 && size == 4) {
        g_004c63ac = *(int *)dataBuf;
        if (fn_46f7e0(g_004b60a0, dataBuf, &size) != 0 && size == 0x48) {
            memcpy(g_00a6a320, dataBuf, 0x48);
            if (fn_46f7e0(g_004b60b0, dataBuf, &size) != 0 && size == 0x48) {
                g_00546acc = 1;
                memcpy(g_00a6a6a0, dataBuf, 0x48);
            }
        }
    }

    fn_46f6b0();
    fn_46f560();
    return 1;
}
