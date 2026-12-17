/*
 * probes/r_464090/READABLE.c -- Clean C reconstruction of 0x00464090 (298 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464090..0x004641B8 (TU 28, GAME), MSVC 5.0 SP3
 *   CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Semantics: converts a design-space rectangle into screen space using two
 *   axis scale factors derived from the current video mode size, then replays
 *   the whole 2D quad pipeline for it:
 *       scaleX = (float)g_004b5c68 * 0.003125f      (width  / 320)
 *       scaleY = (float)g_004b5c6c * 0.004166667f   (height / 240)
 *   The rect's four int fields are multiplied in place and truncated via the
 *   CRT __ftol helper. If the active render target is not the default static
 *   one, the GPU interface is reset and re-parameterised. A draw object is
 *   then allocated for the given polygon budget, one quad is emitted into it,
 *   its polygon list is flushed, and the object is released.
 * - Inputs: ecx = owning scene object (passed straight through to
 *   fn_46b070), edx = a second rect-like descriptor, stack = the rect to
 *   convert/emit. Output: returns 1 (success).
 * - Globals: g_004b5c68 / g_004b5c6c = current screen width / height (read as
 *   unsigned so the x87 FILDLL of a 64-bit temporary matches),
 *   g_004b5c78 / g_004b5c7c = GPU set-param arguments, g_005e96e8 = active
 *   render target, g_00a86160 = default static render target (compare only),
 *   g_005e9c98 = draw context (field 0x1c = polygon capacity),
 *   g_005ea754 = GPU interface object with vtable slots 0x104 / 0x108.
 * - Callees: 0x462200 (scene begin), 0x49cf90 (CRT __ftol), 0x45d6d0 (alloc
 *   draw object), 0x46b070 (emit quad), 0x45e1f0 (flush polygon list),
 *   0x45d840 (object reset/dtor), 0x463f50 (scene end).
 * - Verification: 304 B built vs 304 B span (298 B code + 6 B nop pad),
 *   0 differing bytes, 27 relocations, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Rect4 {
    int x;
    int y;
    int w;
    int h;
} Rect4;

typedef struct RenderTarget RenderTarget;

/* Draw context: polygon budget lives at offset 0x1c. */
typedef struct DrawContext {
    unsigned char pad[0x1c];
    int poly_limit;
} DrawContext;

/* GPU interface object: two function pointers used from its vtable. */
typedef struct Gpu {
    unsigned char pad[0x104];
    void (__fastcall *set_param)(int a, int b, int c); /* slot 0x104 */
    void (__fastcall *reset)(void);                    /* slot 0x108 */
} Gpu;

extern unsigned int g_004b5c68; /* screen width  */
extern unsigned int g_004b5c6c; /* screen height */
extern int g_004b5c78;
extern int g_004b5c7c;
extern const float g_004aa3b4;  /* 0.003125f     */
extern const float g_004aa3b8;  /* 0.004166667f  */
extern RenderTarget *g_005e96e8;
extern RenderTarget g_00a86160; /* default render target */
extern Gpu *g_005ea754;
extern DrawContext *g_005e9c98;

extern void __fastcall fn_462200(void);
extern int __cdecl fn_49cf90(float v);
extern void *__fastcall fn_45d6d0(RenderTarget *target, unsigned int width,
                                 unsigned int height, int poly_limit, int flags);
extern void __fastcall fn_46b070(void *owner, void *obj, Rect4 *desc, Rect4 *rect,
                                 int mode);
extern void __fastcall fn_45e1f0(void *obj, DrawContext *ctx, int a, int b,
                                 unsigned int c, unsigned int d, int e, int f, int g);
extern void __fastcall fn_45d840(void *obj);
extern void __fastcall fn_463f50(void);

int __fastcall t_464090(void *owner, Rect4 *desc, Rect4 *rect)
{
    float scaleX;
    float scaleY;
    void *obj;

    scaleX = (float)g_004b5c68 * g_004aa3b4;
    scaleY = (float)g_004b5c6c * g_004aa3b8;

    fn_462200();

    if (g_005e96e8 != &g_00a86160) {
        g_005ea754->reset();
        g_005ea754->set_param(g_004b5c78, g_004b5c7c, 0x10);
    }

    rect->x = (int)((float)rect->x * scaleX);
    rect->y = (int)((float)rect->y * scaleY);
    rect->w = (int)((float)rect->w * scaleX);
    rect->h = (int)((float)rect->h * scaleY);

    obj = fn_45d6d0(g_005e96e8, g_004b5c68, g_004b5c6c, g_005e9c98->poly_limit, 8);
    fn_46b070(owner, obj, desc, rect, 0);
    fn_45e1f0(obj, g_005e9c98, 0, 0, g_004b5c68, g_004b5c6c, 0, 0, 0);
    fn_45d840(obj);
    fn_463f50();
    return 1;
}
