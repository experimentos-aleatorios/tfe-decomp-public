/*
 * probes/r_459b70/cand.c -- Clean C reconstruction of 0x00459b70 (144 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459b70..0x00459c00 (TU 26, GAME).
 * - Semantics: Queries/initializes video mode info. If g_00545958 == -1,
 *   returns -1. Otherwise ensures mode list is populated via fn_459f00;
 *   on failure shows "Cannot get video modes" via fn_45b2b0. Selects
 *   current mode via fn_464460(g_005ea388), stores to g_0054595c, and
 *   fills output struct (4 shorts) with selected mode index, mode count,
 *   width, height from g_00545898[g_0054595c].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct VideoMode {
    short width;        /* +0x00 */
    short pad2;         /* +0x02 */
    short height;       /* +0x04 */
    char pad6[6];       /* +0x06 */
} VideoMode; /* sizeof == 0x0C */

typedef struct VideoModeOut {
    short modeIndex;    /* +0x00 */
    short modeCount;    /* +0x02 */
    short width;        /* +0x04 */
    short height;       /* +0x06 */
} VideoModeOut;

extern int g_00545958;
extern int g_0054595c;
extern int g_00545960;
extern VideoMode g_00545898[];
extern char g_005ea388[];

extern const char g_004b5e44[]; /* "Cannot get video modes" */

extern int __fastcall fn_459f00(int adapter, VideoMode *modes, int *outCount, int maxCount);
extern void __cdecl fn_45b2b0(int a, const char *msg);
extern int __fastcall fn_464460(void *p);

int __fastcall t_459b70(VideoModeOut *out)
{
    if (g_00545958 == -1)
        return -1;

    if (g_00545960 == 0) {
        if (fn_459f00(g_00545958, g_00545898, &g_00545960, 16) == 0)
            fn_45b2b0(0, g_004b5e44);
        g_0054595c = fn_464460(g_005ea388);
    }

    out->modeIndex = (short)g_0054595c;
    out->modeCount = (short)g_00545960;
    out->width = g_00545898[g_0054595c].width;
    out->height = g_00545898[g_0054595c].height;
    return g_0054595c;
}
