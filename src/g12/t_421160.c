/*
 * probes/r_421160/READABLE.c -- Clean C reconstruction of 0x00421160 (176 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00421160..0x00421210 (TU 12, GAME).
 * - Semantics: Reads a byte state at obj+0x309 (values 0x2A..0x31) and
 *   dispatches to fn_420750(obj, param) with a state-dependent parameter.
 *   Case 0x2E queries fn_4201e0(2) to choose between param 0x2B/0x2A.
 *   Returns 1 if handled, 0 for out-of-range states.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj21160 {
    unsigned char pad[0x309];
    unsigned char state;
} Obj21160;

extern int __fastcall fn_4201e0(int arg);
extern void __fastcall fn_420750(Obj21160 *obj, int param);

int __fastcall t_421160(Obj21160 *obj)
{
    unsigned int state;

    state = obj->state;
    switch (state - 0x2Au) {
    case 4:
        if (fn_4201e0(2) != 0)
            fn_420750(obj, 0x2B);
        else
            fn_420750(obj, 0x2A);
        return 1;
    case 7:
        fn_420750(obj, 0x2E);
        return 1;
    case 0:
        fn_420750(obj, 0x33);
        return 1;
    case 1:
        fn_420750(obj, 0x30);
        return 1;
    case 2:
    case 5:
    case 6:
        fn_420750(obj, 0x31);
        return 1;
    default:
        return 0;
    }
}
