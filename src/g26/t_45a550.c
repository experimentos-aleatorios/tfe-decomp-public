/*
 * probes/r_45a550/cand.c -- Clean C reconstruction of 0x0045a550 (378 B code / 384 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a550..0x0045a6ca (TU 26, GAME).
 * - Semantics: Saves the current settings into the configuration file: opens the
 *   config section, then records the video mode ("%dx%d"), the gamma level, the
 *   detail level, the music volume, the effect volume, the selection index and
 *   the joystick/keystick calibration blobs, closing each group in turn.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct VideoHost {
    unsigned char pad[0xf0];
    int detailIndex;
    int detailCount;
} VideoHost;

typedef struct PadCalib {
    unsigned char bytes[0x48];
} PadCalib;

extern int g_00546ae0;
extern const char g_00546a48[];
extern VideoHost *g_005ea754;
extern int g_004b5c68;
extern int g_004b5c6c;
extern int g_004c63ac;
extern PadCalib g_00a6a320;
extern PadCalib g_00a6a6a0;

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

extern void __fastcall fn_46f4d0(const char *section);
extern void __fastcall fn_46f5b0(const char *group);
extern void __fastcall fn_46f6b0(void);
extern void __fastcall fn_46f780(const char *key, const void *value, int size, int type);
extern void __fastcall fn_46f560(void);
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, int width, int height);
extern unsigned short __fastcall fn_459f70(void);
extern unsigned short __fastcall fn_45a1b0(void);
extern unsigned short __fastcall fn_45a230(void);
extern const char *__fastcall fn_459aa0(int count, int index);

void __fastcall t_45a550(void)
{
    char text[128];
    unsigned char level;

    if (g_00546ae0 == 0) {
        return;
    }

    fn_46f4d0(g_00546a48);
    fn_46f5b0(g_004b5ff8);

    fn_49c8f0(text, g_004b60d0, g_004b5c68, g_004b5c6c);
    fn_46f780(g_004b6010, text, strlen(text), 1);

    level = (unsigned char)fn_459f70();
    fn_46f780(g_004b6018, &level, 1, 2);

    strcpy(text, fn_459aa0(g_005ea754->detailCount, g_005ea754->detailIndex));
    fn_46f780(g_004b6020, text, strlen(text), 1);

    fn_46f6b0();
    fn_46f5b0(g_004b6028);

    level = (unsigned char)fn_45a230();
    fn_46f780(g_004b6030, &level, 1, 2);

    level = (unsigned char)fn_45a1b0();
    fn_46f780(g_004b6038, &level, 1, 2);

    fn_46f6b0();
    fn_46f5b0(g_004b6088);

    fn_46f780(g_004b6090, &g_004c63ac, 4, 2);
    fn_46f780(g_004b60a0, &g_00a6a320, 0x48, 2);
    fn_46f780(g_004b60b0, &g_00a6a6a0, 0x48, 2);

    fn_46f6b0();
    fn_46f560();
}
