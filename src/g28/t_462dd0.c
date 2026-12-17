/*
 * probes/r_462dd0/READABLE.c -- Clean C reconstruction of 0x00462dd0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00462dd0..0x00462e10 (61 B code / 64 B span, TU 28, GAME).
 * - Semantics: If this->field_10 == 8, calls vtable method at offset 0x94 on
 *   this->field_14 with arg 0 (PageLock). On failure, logs " : PageLock (%s)"
 *   via fn_45b2b0 with error string from fn_471770, returns 0. On success returns 1.
 * - Globals/strings: g_004b7134 " : PageLock (%s)".
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj14 {
    int (__stdcall **vtbl)(struct Obj14 *self, int arg);
} Obj14;

typedef struct Obj {
    char pad0[0x10];
    int field_10;
    Obj14 *field_14;
} Obj;

extern const char g_004b7134[];
extern const char *__fastcall fn_471770(int code);
extern void __cdecl fn_45b2b0(int level, const char *fmt, const char *msg);

int __fastcall t_462dd0(Obj *self)
{
    int type;
    Obj14 *obj;
    int hr;

    type = self->field_10;
    obj = self->field_14;
    if (type != 8) {
        return 0;
    }

    hr = ((int (__stdcall *)(Obj14 *, int))obj->vtbl[0x94 / 4])(obj, 0);
    if (hr != 0) {
        fn_45b2b0(8, g_004b7134, fn_471770(hr));
        return 0;
    }

    return 1;
}
