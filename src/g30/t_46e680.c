#include <windows.h>

__declspec(dllimport) HANDLE __stdcall GetCurrentProcess(void);
__declspec(dllimport) unsigned long __stdcall GetPriorityClass(HANDLE);
__declspec(dllimport) HANDLE __stdcall GetCurrentThread(void);
__declspec(dllimport) int __stdcall GetThreadPriority(HANDLE);
__declspec(dllimport) HANDLE __stdcall CreateSemaphoreA(void *, long, long, const char *);
__declspec(dllimport) int __stdcall SetPriorityClass(HANDLE, unsigned long);
__declspec(dllimport) int __stdcall SetThreadPriority(HANDLE, int);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
__declspec(dllimport) HANDLE __stdcall CreateThread(void *, unsigned long, unsigned long (__stdcall *)(void *), void *, unsigned long, unsigned long *);

typedef struct Obj45d890 {
    int field_00;
    int field_04;
    int field_08;
    unsigned char pad0c[0x18];
    long field_24;
} Obj45d890;

typedef struct ScaledRect { int x0; int y0; int x1; int y1; } ScaledRect;
typedef struct Screen { unsigned char pad0[0x2c]; } Screen;

extern Obj45d890 *g_00a86160;
extern ScaledRect g_00a83ce0;
extern void *g_00a83cf0;
extern int g_00a86004;
extern int g_007a0348;
extern int g_00a84294;
extern int g_00a84140;
extern volatile int g_00a84230;
extern int g_00a84168;
extern HANDLE g_00a84470;
extern HANDLE g_00a842c0;
extern HANDLE g_00a84260;
extern HANDLE g_00a84264;
extern int g_00a8673c;
extern Screen *g_007a0330;
extern char g_004b89f4[];

extern void __fastcall fn_46c6b0(void);
extern void __fastcall fn_46dd30(void);
extern void __fastcall fn_45d500(int value);
extern void __fastcall fn_45d890(Obj45d890 *this, long value);
extern void __fastcall fn_46de30(void *a, int fontName);
extern void __fastcall fn_46e3c0(void);
extern void __fastcall fn_46df00(int level);
extern void __fastcall fn_46ef20(Screen *src, unsigned int duration);
extern void __fastcall fn_47dc10(void);
extern int __cdecl fn_45b2b0(int a1, const char *msg, ...);
extern void __fastcall fn_46e670(void);
extern void __fastcall fn_46e650(int arg);
extern unsigned long __stdcall fn_46e130(void *arg);

int __fastcall t_46e680(void *arg1, int arg2, int preload, int level, int onDone)
{
    Obj45d890 *obj;
    int mode;
    unsigned long savedPriority;
    unsigned long threadId;

    obj = g_00a86160;
    g_00a83ce0.x0 = 0;
    g_00a83ce0.x1 = obj->field_04;
    g_00a83ce0.y0 = 0;
    g_00a83ce0.y1 = obj->field_08;
    g_00a83cf0 = (void *)onDone;
    g_00a84294 = 0;
    g_00a84140 = 0;
    g_00a84230 = 0;
    g_00a84168 = 0;

    if (level < 0) level = 0;
    if (level > 0x3f) level = 0x3f;
    if (level == 0) {
        g_007a0348 = -10000;
    } else {
        g_007a0348 = (level - 0x40) << 5;
    }

    mode = g_00a86004;
    fn_45d890(obj, (long)fn_46e670);
    fn_45d500((int)fn_46e650);

    savedPriority = GetPriorityClass(GetCurrentProcess());
    GetThreadPriority(GetCurrentThread());

    g_00a84470 = CreateSemaphoreA(0, 10, 20, 0);
    g_00a842c0 = CreateSemaphoreA(0, 0, 20, 0);

    fn_46c6b0();
    fn_46de30(arg1, arg2);
    fn_46c6b0();
    fn_46e3c0();
    fn_46c6b0();

    g_00a84260 = CreateThread(0, 0, fn_46e130, 0, 0, &threadId);
    g_00a84264 = GetCurrentThread();
    SetPriorityClass(GetCurrentProcess(), 0x100);
    SetThreadPriority(g_00a84260, 15);
    Sleep(1000);

    fn_46df00(level);
    fn_45d500(mode);

    if (preload > 0) {
        fn_46ef20(g_007a0330, (unsigned int)preload);
    }
    if (onDone) {
        ((void (__cdecl *)(void))g_00a83cf0)();
    }
    while (g_00a84230 == 0) {
    }
    fn_46dd30();
    if (g_00a8673c) {
        fn_47dc10();
    }
    SetPriorityClass(GetCurrentProcess(), savedPriority);

    if (g_00a84294) {
        fn_45b2b0(0, g_004b89f4);
        return 0;
    }
    return (g_00a84168 + 1) == 1;
}
