/*
 * probes/r_422f80/cand.c -- Clean C reconstruction of 0x00422f80
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422f80..0x00422fee (112 B, TU 12, GAME).
 * - __fastcall: ECX = unknown struct ptr, EDX = output struct ptr (esi),
 *   stack arg at [esp+8] on entry / [esp+4] after push esi = 4 bytes (ret 0x4).
 * - Reads g_00a319f0 (int ptr); if NULL returns early. Otherwise initializes
 *   output fields, copies 3 shorts from ECX, sets constants 0x100, stores stack arg,
 *   calls fn_418dd0() for a flag bit, calls fn_44f5c0(obj->field_04) for a short.
 * - Callees: fn_418dd0 (int __fastcall, no args), fn_44f5c0 (short __fastcall, Obj*).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj {
    char pad[4];
    struct Obj *field_04;
} Obj;

typedef struct Src {
    short s0;
    short s2;
    short s4;
} Src;

typedef struct Out {
    short field_00;       /* 0x00 */
    char  pad02[0x0E];    /* 0x02 */
    Obj  *field_10;       /* 0x10 */
    short field_14;       /* 0x14 */
    short field_16;       /* 0x16 */
    short field_18;       /* 0x18 */
    char  pad1A[0x12];    /* 0x1A */
    short field_2C;       /* 0x2C */
    short field_2E;       /* 0x2E */
    short field_30;       /* 0x30 */
    char  pad32[0x04];    /* 0x32 */
    short field_36;       /* 0x36 */
    short field_38;       /* 0x38 */
    char  pad3A[0x02];    /* 0x3A */
    short field_3C;       /* 0x3C */
    char  pad3E[0x02];    /* 0x3E */
    int   field_40;       /* 0x40 */
    int   field_44;       /* 0x44 */
} Out;

extern Obj *g_00a319f0;
extern int __fastcall fn_418dd0(void);
extern short __fastcall fn_44f5c0(Obj *obj);

void __fastcall t_422f80(Src *src, Out *out, int arg)
{
    out->field_10 = g_00a319f0;
    if (g_00a319f0 == 0) {
        return;
    }
    out->field_00 = 2;
    out->field_14 = src->s0;
    out->field_16 = src->s2;
    out->field_18 = src->s4;
    out->field_30 = 0x100;
    out->field_2E = 0x100;
    out->field_2C = 0x100;
    out->field_44 = arg;
    out->field_40 = 0;
    out->field_38 = 0;
    out->field_3C = (short)(fn_418dd0() & 1);
    out->field_36 = fn_44f5c0(out->field_10->field_04);
}
