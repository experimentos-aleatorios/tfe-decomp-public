/*
 * probes/r_497e50/READABLE.c -- Clean C reconstruction of 0x00497e50 (206 B / 208 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497e50..0x00497f20 (TU 101, GAME region).
 * - Semantics: encode_mcu_gather (IJG libjpeg jchuff). If restart_interval (+0xc0)
 *   != 0, manages restarts_to_go at entropy->last_dc_val[4] (+0x24): when 0,
 *   zeroes last_dc_val[0..comps_in_scan) and reloads from restart_interval,
 *   then decrements. Iterates blocks_in_MCU (+0x108) calling fn_497f20
 *   (htest_one_block) and storing DC value into last_dc_val[ci]. Returns 1.
 * - Signature: int __fastcall t_497e50(Obj *obj, short **param2)
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 208/208 B (206 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Sub164 {
    char pad0[0x14];
    int arr14[14];      /* 0x14 .. 0x4c */
    int arr4c[4];       /* 0x4c */
    int arr5c[4];       /* 0x5c */
} Sub164;

typedef struct ObjF0 {
    char pad0[0x14];
    int field_14;
    int field_18;
} ObjF0;

typedef struct Obj {
    char pad0[0xc0];
    int field_c0;       /* 0xc0 */
    char padc4[0x28];
    int field_ec;       /* 0xec */
    ObjF0 *f0[6];       /* 0xf0 */
    int field_108;      /* 0x108 */
    int field_10c[1];   /* 0x10c */
    char pad110[0x54];
    Sub164 *field_164;  /* 0x164 */
} Obj;

extern void __fastcall fn_497f20(short *a, int b, int c, int d);

int __fastcall t_497e50(Obj *obj, short **param2)
{
    Sub164 *sub = obj->field_164;
    int i;

    if (obj->field_c0 != 0) {
        if (sub->arr14[4] == 0) {
            for (i = 0; i < obj->field_ec; i++)
                sub->arr14[i] = 0;
            sub->arr14[4] = obj->field_c0;
        }
        sub->arr14[4]--;
    }

    for (i = 0; i < obj->field_108; i++) {
        int idx = obj->field_10c[i];
        ObjF0 *entry = obj->f0[idx];
        fn_497f20(param2[i], sub->arr14[idx], sub->arr4c[entry->field_14], sub->arr5c[entry->field_18]);
        sub->arr14[idx] = param2[i][0];
    }

    return 1;
}
