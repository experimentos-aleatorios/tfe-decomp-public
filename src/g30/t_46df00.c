/*
 * PORT NOTES:
 * - Target: PC.EXE @ 0x0046df00 (559 B code / 560 B span, GAME TU 30)
 * - Calling convention: void __fastcall t_46df00(void)
 * - Uses __declspec(dllimport) __stdcall Win32 synchronization/thread APIs
 *   (WaitForSingleObject, ReleaseSemaphore, SuspendThread, ResumeThread, Sleep)
 *   which MSVC 5.0 /O2 hoists into callee-saved registers (ebp/esi/ebx).
 * - g_00a842a8 and g_00a8424c are unsigned short; rate division uses unsigned int
 *   to match divl on (1000 * (i + 1)) / rate.
 * - Verified: screen.py PASS (differing=0), lawcheck CLEAN, verify.py PLANT OK.
 */

typedef struct Obj45d8a0 {
    char pad0[4];
    int field4;
    int field8;
} Obj45d8a0;

typedef struct SoundObj {
    char pad0[0x3c];
    void *buf;
} SoundObj;

typedef struct This46BE80 {
    char pad[0x3c];
    void *obj3C;
} This46BE80;

__declspec(dllimport) int __stdcall ResumeThread(void *hThread);
__declspec(dllimport) int __stdcall ReleaseSemaphore(void *hSemaphore, int lReleaseCount, int *lpPreviousCount);
__declspec(dllimport) unsigned int __stdcall WaitForSingleObject(void *hHandle, unsigned int dwMilliseconds);
__declspec(dllimport) int __stdcall SuspendThread(void *hThread);
__declspec(dllimport) void __stdcall Sleep(unsigned int dwMilliseconds);

extern void __fastcall fn_45d8a0(Obj45d8a0 *self);
extern void __fastcall fn_46b540(SoundObj *obj, int volume);
extern int __fastcall fn_46be80(This46BE80 *self, void *param);
extern void __fastcall fn_46c6b0(void);
extern void __fastcall fn_46da50(int a);
extern int __fastcall fn_46dca0(void);
extern void __fastcall fn_47dc20(void);
extern void __fastcall fn_47dc50(void);
extern int __fastcall fn_47dc70(void *a, int b, void *c, int d);

extern void *g_007a0330;
extern int g_007a0338;
extern int g_007a0348;
extern int g_00a84140;
extern int g_00a84168;
extern void *g_00a84180[];
extern unsigned short g_00a8424c;
extern void *g_00a84260;
extern int g_00a84288;
extern int g_00a84294;
extern unsigned short g_00a842a8;
extern void *g_00a842c0;
extern void *g_00a84470;
extern int g_00a84478;
extern int g_00a84480;
extern SoundObj g_00a844a0;
extern Obj45d8a0 *g_00a86160[];
extern int g_00a8673c;

void __fastcall t_46df00(void) {
    int flag;
    int lag;
    int i;
    int idx;
    int count;
    unsigned int rate;
    int elapsed;
    int diff;

    flag = 0;
    lag = 0;
    g_00a84480 = 0;

    for (i = 0; i < 10; i++) {
        WaitForSingleObject(g_00a842c0, 0xffffffff);
    }

    ReleaseSemaphore(g_00a842c0, 8, 0);
    ReleaseSemaphore(g_00a84470, 8, 0);

    idx = 0;
    count = g_00a842a8;
    rate = g_00a8424c;

    for (i = 0; i < count; i++) {
        while (WaitForSingleObject(g_00a842c0, 0x640) == 0x102) {
            Sleep(0);
        }

        if (fn_47dc70(g_00a84180[idx], i, g_007a0330, lag) != 0) {
            g_00a84140 = 1;
            g_00a84168 = 1;
        }

        if (i == 0) {
            SuspendThread(g_00a84260);
            if (g_00a8673c != 0) {
                fn_47dc20();
                fn_46b540(&g_00a844a0, -1);
                fn_46b540(&g_00a844a0, g_007a0348);
            }
            fn_46c6b0();
            if (g_00a8673c != 0) {
                while (flag == 0) {
                    fn_46be80((This46BE80 *)&g_00a844a0, &flag);
                }
            }
            g_00a84478 = fn_46dca0();
            ResumeThread(g_00a84260);
        }

        if (g_00a84140 != 0 || g_00a84294 != 0) {
            break;
        }

        if (g_00a84288 != 0) {
            fn_46da50(g_00a84480);
        }

        idx++;
        if (idx >= 20) {
            idx = 0;
        }

        ReleaseSemaphore(g_00a84470, 1, 0);
        fn_46c6b0();

        elapsed = fn_46dca0() - g_00a84478;
        diff = (int)(((unsigned int)(1000 * (i + 1)) / rate) - elapsed);
        if (diff > 0) {
            lag = 0;
            Sleep(diff);
        } else {
            lag = 1;
        }

        g_00a84480++;
        if (g_007a0338 != 0) {
            fn_45d8a0(g_00a86160[0]);
            g_007a0338 = 0;
        }
    }

    if (g_00a8673c != 0) {
        fn_47dc50();
    }
    g_00a84140 = 1;
}
