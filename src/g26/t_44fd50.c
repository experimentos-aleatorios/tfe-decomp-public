/*
 * probes/r_44fd50/READABLE.c -- Clean C reconstruction of 0x0044fd50 (160 B, TU 26)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044fd50..0x0044fdf0 (160 B code / 160 B span, TU 26, GAME).
 * - Semantics: Per-tick entity update: calls fn_44ffa0, dispatches sub->field_304 to
 *   fn_407070 or fn_451b60 based on g_00a366d7 and g_004c6560->field_2f2, and triggers
 *   fn_44f8b0 / fn_44f970 on input/state flags.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 160/160 B exact match, 0 differing bytes, 12/12 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Sub148 {
    u8 pad[0x304];
    u8 field_304;
};

struct Obj {
    u8 pad[0x148];
    struct Sub148 *field_148;
};

struct Cfg {
    u8 pad[0x2f2];
    u8 field_2f2;
};

extern void __fastcall fn_44ffa0(struct Obj *self);
extern void __fastcall fn_407070(struct Obj *self, u32 val);
extern void __fastcall fn_451b60(struct Obj *self, u16 val);
extern void __fastcall fn_44f8b0(struct Obj *self);
extern void __fastcall fn_44f970(struct Obj *self);

extern u8 g_00a366d7;
extern struct Cfg *g_004c6560;
extern unsigned int *g_004b5c58;
extern short g_00a371dc;

void __fastcall t_44fd50(struct Obj *self)
{
    struct Sub148 *sub;

    fn_44ffa0(self);

    sub = self->field_148;
    if (sub != 0) {
        if ((!g_00a366d7 && g_004c6560->field_2f2 < 2) ||
            (g_00a366d7 && g_004c6560->field_2f2 >= 2)) {
            fn_407070(self, (u32)sub->field_304);
        } else {
            fn_451b60(self, (u16)sub->field_304);
        }
    }

    if ((g_004b5c58[0] & 2) && g_00a371dc == 3) {
        fn_44f8b0(self);
    }

    if (g_00a371dc == 0x81) {
        fn_44f8b0(self);
    }

    if (g_00a371dc == (short)0x80 || g_00a371dc == (short)0x82) {
        fn_44f970(self);
    }
}
