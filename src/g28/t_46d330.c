/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0046d330 (TU 28) - LSMOVIE open/play/stop driver.
 * Locals: 256-byte command buffer, RECT destination, key colour and a
 * return-code temp; the RECT sits directly above the buffer so the
 * original 0x114-byte frame is reproduced.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
#include <stdlib.h>
#include <string.h>
#pragma intrinsic(memcpy, strcpy)

__declspec(dllimport) void __stdcall Sleep(unsigned long ms);

typedef struct Surface {
    int field_00;
    int width;
    int height;
    int field_0c;
    unsigned int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
} Surface;

typedef struct Rect {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern Surface *g_00a86160;
extern void *g_00a86130;
extern int g_007a0328;
extern int g_007a032c;
extern int g_0079eec4;
extern char g_007a0228[];

extern const char g_004b8908[];
extern const char g_004b8918[];
extern const char g_004b892c[];
extern const char g_004b8940[];
extern const char g_004b8960[];
extern const char g_004b8988[];
extern const char g_004b89a4[];
extern const char g_004b89c0[];

extern void __fastcall fn_45c040(char *dst);
extern int __cdecl fn_46d220(const char *fmt, ...);
extern void __cdecl fn_45b3c0(const char *fmt, ...);
extern void __fastcall fn_46b270(void);
extern void __fastcall fn_46b250(void);
extern int __fastcall fn_4749e0(int mode, void *self, int a, int b, int c);
extern void __fastcall fn_45e470(Surface *s, int x1, int y1, int x2, int y2, unsigned int color);
extern void __fastcall fn_45d400(void);
extern int __fastcall fn_4582e0(void *this);

int __fastcall t_46d330(const char *name, const char *subname)
{
    char buf[0x100];
    Rect rc;
    int color;
    int ret;
    char *d;

    rc.right = g_00a86160->width;
    rc.bottom = g_00a86160->height;
    rc.left = 0;
    rc.top = 0;
    d = buf;
    strcpy(d, subname);
    fn_45c040(d);
    ret = fn_46d220(g_004b89c0, name, buf);
    if (ret == 0) {
        return 0;
    }
    g_007a0328 = atoi(g_007a0228);
    ret = fn_46d220(g_004b89a4, g_00a86130);
    if (ret == 0) {
        fn_46d220(g_004b8908);
        g_007a0328 = 0;
        return 0;
    }
    if (g_0079eec4 != 0) {
        fn_45b3c0(g_004b8988);
    } else {
        fn_46b270();
    }
    fn_46d220(g_004b8960, rc.left, rc.top, rc.right, rc.bottom);
    fn_46d220(g_004b8940);
    color = atoi(g_007a0228);
    d = (char *)&color;
    fn_45e470(g_00a86160, 0, 0, g_00a86160->width, g_00a86160->height,
        fn_4749e0(g_00a86160->field_2c, 0, d[0], d[1], d[2]));
    ret = fn_46d220(g_004b892c);
    if (ret == 0) {
        fn_46d220(g_004b8908);
        g_007a0328 = 0;
        if (g_0079eec4 == 0) {
            fn_46b250();
        }
        return 0;
    }
    g_007a032c = 1;
    while (fn_4582e0((void *)0x1b) == 0) {
        if (g_007a032c == 0) {
            break;
        }
        if (fn_4582e0((void *)0x20) != 0) {
            break;
        }
        fn_45d400();
        Sleep(100);
    }
    fn_46d220(g_004b8918);
    fn_46d220(g_004b8908);
    g_007a0328 = 0;
    if (g_0079eec4 == 0) {
        fn_46b250();
    }
    return 1;
}
