/*
 * probes/r_4625a0/READABLE.c -- Clean C reconstruction of 0x004625a0 (69 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004625a0..0x004625f0 (TU 27, GAME).
 * - Semantics: Recreates a surface-like object. Saves fields at +4 and +0x10,
 *   calls fn_462e10 (destroy/release) on it, then fn_462a20 to recreate with
 *   (ctx, obj, field4, field4, field10). On failure, reports error
 *   "cannot recreate surface" via fn_45b2b0(8, msg) and returns 0; on success
 *   returns 1.
 * - __fastcall: ecx = ctx, edx = obj.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __fastcall fn_462e10(void *obj);
extern int __fastcall fn_462a20(void *ctx, void *obj, int a2, int a3, int a4);
extern void __cdecl fn_45b2b0(int code, const char *msg);
extern const char g_004b6ec4[];

typedef struct Obj4625a0 {
    char pad0[4];
    int field4;
    char pad8[8];
    int field10;
} Obj4625a0;

int __fastcall t_4625a0(void *ctx, Obj4625a0 *obj)
{
    Obj4625a0 *saved_obj = obj;
    void *saved_ctx = ctx;
    int v4 = saved_obj->field4;
    int v10 = saved_obj->field10;

    fn_462e10(saved_obj);
    if (fn_462a20(saved_ctx, saved_obj, v4, v4, v10) == 0) {
        fn_45b2b0(8, g_004b6ec4);
        return 0;
    }
    return 1;
}
