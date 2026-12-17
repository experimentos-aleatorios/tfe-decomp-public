/*
 * probes/r_421210/READABLE.c -- Clean C reconstruction of 0x00421210
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00421210 (172 B code / 176 B span, TU 12, GAME).
 * - Semantics: Reads a byte at obj+0x309, dispatches on values 0x2A..0x31.
 *   Recognized cases call fn_420750(obj, mapped_value) and return 1.
 *   Unrecognized values (including 0x2B, which maps to the default slot)
 *   return 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (176 B, 0 differing), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Obj421210 {
    char pad[0x309];
    unsigned char field_309;
} Obj421210;

extern void __fastcall fn_420750(Obj421210 *obj, int param);

int __fastcall t_421210(Obj421210 *obj)
{
    switch (obj->field_309) {
    case 0x2E:
        fn_420750(obj, 0x2D);
        return 1;
    case 0x2F:
        fn_420750(obj, 0x2C);
        return 1;
    case 0x30:
        fn_420750(obj, 0x2E);
        return 1;
    case 0x31:
        fn_420750(obj, 0x2A);
        return 1;
    case 0x2A:
        fn_420750(obj, 0x33);
        return 1;
    case 0x2C:
        fn_420750(obj, 0x2B);
        return 1;
    case 0x2D:
        fn_420750(obj, 0x2F);
        return 1;
    default:
        return 0;
    }
}
