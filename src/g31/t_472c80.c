/*
 * probes/r_472c80/READABLE.c -- Clean C reconstruction of 0x00472c80 (128 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00472c80..0x00472d00 (TU 31, GAME region).
 * - Semantics: When the input object's flags have bit 0x1000 set, zeroes a 14-dword
 *   (56-byte) local work area, copies three fields from the input, calls helper
 *   0x00472f20 with the embedded object pointer (in ECX) and field8 (in EDX), and
 *   stores its result in the local's result slot. If the helper returned nonzero,
 *   checks a global registry (0x007a0c08): when it has both a current object and a
 *   second field (0x568), and the local's field1C matches the object's field1C,
 *   overrides the result with the object's field2C. Finally dispatches through the
 *   global function pointer at 0x007a0c0c (fastcall, local passed in ECX). Always
 *   returns 1; uses stdcall with an 8-byte argument cleanup (ret $8).
 * - Globals: g_007a0c08 (registry struct: object pointer at +0, sentinel at +0x568),
 *   g_007a0c0c (dispatch function pointer). Helper: fn_472f20.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct S472c80Arg {
    unsigned char pad0[4];
    unsigned int flags;
    unsigned int field8;
    unsigned int fieldC;
    unsigned char pad10[0x38];
    unsigned char field48;
    unsigned char pad49[0x0B];
    unsigned int field54;
} S472c80Arg;

typedef struct S472c80Local {
    unsigned int field0;
    unsigned int field4;
    unsigned int field8;
    unsigned int fieldC;
    unsigned int field10;
    unsigned int field14;
    unsigned int field18;
    unsigned int field1C;
    unsigned int field20;
    unsigned int field24;
    unsigned int field28;
    unsigned int field2C;
    unsigned int field30;
    unsigned int field34;
} S472c80Local;

typedef struct S472c80Obj {
    unsigned char pad0[0x1C];
    unsigned int field1C;
    unsigned char pad20[0x0C];
    unsigned int field2C;
} S472c80Obj;

typedef struct S472c80Global {
    S472c80Obj *field0;
    unsigned char pad4[0x564];
    void *field568;
} S472c80Global;

extern int __fastcall fn_472f20(void *p, int v);
extern S472c80Global *g_007a0c08;
extern void (__fastcall *g_007a0c0c)(S472c80Local *p);

int __stdcall t_472c80(S472c80Arg *arg, int unused)
{
    S472c80Local local;
    unsigned int *p = (unsigned int *)&local;
    int i;

    for (i = 0; i < 14; i++) {
        p[i] = 0;
    }

    if (arg->flags & 0x1000) {
        S472c80Global *g;

        local.field4 = arg->fieldC;
        local.field8 = arg->field8;
        local.field1C = arg->field54;
        local.field2C = fn_472f20(&arg->field48, arg->field8);
        if (local.field2C != 0) {
            S472c80Obj *obj = g_007a0c08->field0;
            if (obj != 0 && g_007a0c08->field568 != 0 &&
                local.field1C == obj->field1C) {
                local.field2C = obj->field2C;
            }
            g_007a0c0c(&local);
        }
    }
    return 1;
}
