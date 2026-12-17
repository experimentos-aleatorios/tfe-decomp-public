#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/*
 * probes/r_409ca0/cand.c -- Clean C reconstruction of 0x00409ca0 (115 B + 13 B pad = 128 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00409ca0..0x00409d20 (TU 0, GAME).
 * - Semantics: If this->field_2c is set, optionally calls fn_40bb70 when
 *   g_004c63c8 and flag bit 0 at +0x248 are set, looks up a byte in data[field_2c]
 *   via fn_409e00; on success calls fn_409ed0, stores low byte of data ptr at +0x304,
 *   and optionally calls fn_40ba10; on failure stores 0xFF at +0x304.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef unsigned char u8;

typedef struct Obj409ca0 {
    u8 pad0[0x2c];
    int field_2c;           /* 0x2c */
    u8 pad30[0x248 - 0x30];
    u8 flags_248;           /* 0x248 */
    u8 pad249[0x304 - 0x249];
    u8 field_304;           /* 0x304 */
} Obj409ca0;

extern int g_004c63c8;

extern void __fastcall fn_40bb70(Obj409ca0 *obj);
extern void *__fastcall fn_409e00(Obj409ca0 *obj, int idx, int flag);
extern void __fastcall fn_409ed0(Obj409ca0 *obj, void *p, int flag);
extern void __fastcall fn_40ba10(Obj409ca0 *obj, int a, int flag);

void __fastcall t_409ca0(Obj409ca0 *obj, u8 *data)
{
    void *res;

    if (obj->field_2c == 0)
        return;

    if (g_004c63c8 && (obj->flags_248 & 1))
        fn_40bb70(obj);

    res = fn_409e00(obj, data[obj->field_2c], 0);
    if (res) {
        fn_409ed0(obj, res, 0);
        obj->field_304 = (u8)(unsigned int)data;
        if (g_004c63c8 && (obj->flags_248 & 1))
            fn_40ba10(obj, g_004c63c8, 1);
    } else {
        obj->field_304 = 0xff;
    }
}
