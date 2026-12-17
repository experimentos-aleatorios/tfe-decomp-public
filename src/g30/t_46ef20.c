/*
 * probes/r_46ef20/READABLE.c -- Clean C reconstruction of 0x0046ef20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046ef20..0x0046f14f (559 B code / 560 B span, TU 30, GAME)
 *   + authentic .rdata 0x004aa500..0x004aa508 (8 B: 1.0f, 0.0f).
 * - Semantics: Fades a 16-bit RGB555/RGB565 surface (`src`) to black over
 *   `duration` ms. Snapshots `src` into a temporary surface (`copy`), then
 *   loops computing `fade = 1.0 - elapsed / duration` (clamped to `0.0f`),
 *   locks `src`, scales pixels from `copy` into `src` (with `(unsigned char)`
 *   truncation in the original binary), unlocks, and blits to `g_00a86160`.
 * - Shared TU 30 .rdata doubles: g_004aa490 = 1.0, g_004aa4c0 = 0.0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj45d840 {
    unsigned char pad0[0x0c];
    void *field_0c;
    unsigned int field_10;
} Obj45d840;

typedef struct Screen {
    unsigned int field_00;
    int field_04;
    int field_08;
    unsigned short *field_0c;
    unsigned int field_10;
    unsigned char pad14[0x08];
    int field_1c;
    unsigned char pad20[0x0c];
    int field_2c;
} Screen;

typedef struct ScaledRect {
    int x0;
    int y0;
    int x1;
    int y1;
} ScaledRect;

extern Screen *__fastcall fn_45d6d0(Screen **ctx, int width, int height, int bpp, int flags);
extern void __fastcall fn_45d840(Obj45d840 *obj);
extern void __fastcall fn_45e1f0(Screen *dst, Screen *src, int a3, int a4, int width, int height, int a7, int a8, int a9);
extern void __fastcall fn_45e770(Screen *s);
extern void __fastcall fn_45e7e0(Screen *s);
extern unsigned int __fastcall fn_45e8a0(void);
extern void __fastcall fn_46b070(Screen *src, Screen *dst, ScaledRect *srcRect, ScaledRect *dstRect, int flag);
extern void __fastcall fn_46c6b0(void);

extern const double g_004aa490; /* 1.0 */
extern const double g_004aa4c0; /* 0.0 */
extern int g_004b6ae0;
extern ScaledRect g_00a83ce0;
extern Screen *g_00a86160;

void __fastcall t_46ef20(Screen *src, unsigned int duration)
{
    Screen *copy;
    ScaledRect rect;
    unsigned int start_time;
    unsigned int cur_time;
    float fade;
    int y;
    int x;
    unsigned short *src_ptr;
    unsigned short *dst_ptr;

    copy = fn_45d6d0(&g_00a86160, src->field_04, src->field_08, 16, g_004b6ae0);
    fn_45e1f0(src, copy, 0, 0, src->field_04, src->field_08, 0, 0, 0);

    rect.x0 = 0;
    rect.y0 = 0;
    rect.x1 = 319;
    rect.y1 = 239;

    start_time = fn_45e8a0();
    cur_time = start_time;
    fade = 1.0f;

    while (fade != 0.0f) {
        fn_46c6b0();
        fade = (float)(g_004aa490 - (float)(int)(cur_time - start_time) / (float)duration);
        if (fade < g_004aa4c0) {
            fade = 0.0f;
        }
        fn_45e770(src);
        src_ptr = src->field_0c;
        dst_ptr = copy->field_0c;
        if (g_00a86160->field_2c == 4) {
            for (y = 0; y < src->field_08; y++) {
                for (x = 0; x < src->field_04; x++) {
                    unsigned short px = *dst_ptr;
                    int r = ((px >> 10) & 0x1f) * (unsigned char)fade;
                    int g = ((px >> 5) & 0x1f) * (unsigned char)fade;
                    int b = (px & 0x1f) * (unsigned char)fade;
                    *src_ptr++ = (unsigned char)((r << 10) + (g << 5) + b);
                    dst_ptr++;
                }
                src_ptr += src->field_04 - (src->field_00 >> 1);
            }
        } else {
            for (y = 0; y < src->field_08; y++) {
                for (x = 0; x < src->field_04; x++) {
                    unsigned short px = *dst_ptr;
                    int r = ((px >> 11) & 0x1f) * (unsigned char)fade;
                    int g = ((px >> 5) & 0x3f) * (unsigned char)fade;
                    int b = (px & 0x1f) * (unsigned char)fade;
                    *src_ptr++ = (unsigned char)((r << 11) + (g << 5) + b);
                    dst_ptr++;
                }
                src_ptr += src->field_04 - (src->field_00 >> 1);
            }
        }
        fn_45e7e0(src);
        fn_46b070(src, g_00a86160, &rect, &g_00a83ce0, 0);
        cur_time = fn_45e8a0();
    }

    fn_45d840((Obj45d840 *)copy);
}
