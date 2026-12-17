/*
 * probes/r_47dc70/cand.c -- Candidate for 0x0047dc70
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047dc70..0x0047ddd0 (351 B code / 352 B span, TU 48, GAME).
 * - __fastcall: Header *ctx in ecx, flags in edx, param3/param4 on stack; ret 0x8.
 *   FPO frame 0x38 with ebx/esi/edi saved; 16-byte Rect followed by a 10-word
 *   input buffer occupy the whole local frame.
 * - Initializes the Rect, ticks the frame counter, dispatches one of two draw
 *   paths selected by flags bit 0, then polls input; returns 1 on dismissal.
 */

typedef struct Header { int a; int b; int c; } Header;
typedef struct Rect { int left; int top; int right; int bottom; } Rect;
typedef struct ScaledRect { int x0; int y0; int x1; int y1; } ScaledRect;

extern int g_007bcef8;
extern unsigned int *g_00a8414c;
extern unsigned int *g_00a84154;
extern unsigned int *g_00a84160;
extern unsigned int *g_00a8416c;
extern int g_00a84290;
extern unsigned int *g_00a84490;
extern unsigned int *g_00a844ec;
extern ScaledRect g_00a83ce0;
extern void *g_00a86160;

extern void __fastcall fn_47ddd0(Header *p);
extern void __fastcall fn_47de20(void *ctx, int a2, int a3, int a4, int a5, int a6);
extern void __fastcall fn_4856c0(int ecx, int edx, int a3, int a4, int a5);
extern void __fastcall fn_46b070(void *dst, void *src, Rect *dstRect, ScaledRect *srcRect, int mode);
extern int __fastcall fn_471d80(int a, void *b);
extern int __fastcall fn_4582e0(int a);

int __fastcall t_47dc70(Header *ctx, int flags, int param3, int param4)
{
    Rect rect;
    int buf[10];

    rect.left = 0;
    rect.top = 0;
    rect.right = 0x13f;
    rect.bottom = 0xef;

    fn_47ddd0(ctx);

    if (param4 != 0) {
        ++g_007bcef8;
        if (g_007bcef8 == 8) {
            param4 = 0;
            g_007bcef8 = 0;
        }
    } else {
        g_007bcef8 = 0;
    }

    if (flags & 1) {
        fn_47de20(g_00a8414c, g_00a84490, g_00a84160, g_00a84154, g_00a844ec, g_00a8416c);
        if (param4 == 0)
            fn_4856c0(param3, g_00a84290, g_00a8414c, g_00a84490, g_00a84160);
    } else {
        fn_47de20(g_00a84154, g_00a844ec, g_00a8416c, g_00a8414c, g_00a84490, g_00a84160);
        if (param4 == 0)
            fn_4856c0(param3, g_00a84290, g_00a84154, g_00a844ec, g_00a8416c);
    }

    if (param4 == 0)
        fn_46b070((void *)param3, g_00a86160, &rect, &g_00a83ce0, 0);

    return (fn_471d80(1, buf) != 0 && buf[9] != 0)
        || fn_4582e0(0x1b) != 0
        || fn_4582e0(0x0d) != 0
        || fn_4582e0(0x20) != 0;
}
