/*
 * probes/r_46c120/READABLE.c -- Clean C reconstruction of 0x0046c120
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c120..0x0046c170 (71 B code / 80 B span, TU 28, GAME).
 * - Semantics: Stops CD audio playback if active. Returns 0 if g_00a86740 is 0.
 *   Otherwise, if g_0079eed8 is set, sends "stop cdaudio" via mciSendStringA
 *   (4 NULL args). Then kills timer (g_00a86130, 0xfada0) via KillTimer,
 *   clears g_0079eed8, and returns 1.
 * - Globals: g_00a86740 (int, guard), g_0079eed8 (int, cd-playing flag),
 *   g_00a86130 (HWND/int, timer window handle).
 * - Imports: WINMM.dll!mciSendStringA, USER32.dll!KillTimer.
 * - String: g_004b8258 "stop cdaudio".
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a86740;
extern int g_0079eed8;
extern int g_00a86130;
extern const char g_004b8258[];

extern int (__stdcall *g_004aa264)(const char *, char *, unsigned int, int);
extern int (__stdcall *g_004aa21c)(int, unsigned int);

int __fastcall t_46c120(void)
{
    if (g_00a86740 == 0) {
        return 0;
    }

    if (g_0079eed8 != 0) {
        g_004aa264(g_004b8258, 0, 0, 0);
    }

    g_004aa21c(g_00a86130, 0xfada0u);
    g_0079eed8 = 0;
    return 1;
}
