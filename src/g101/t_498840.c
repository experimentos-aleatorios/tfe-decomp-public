/*
 * probes/r_498840/READABLE.c -- Clean C reconstruction of 0x00498840 (180 B code / 192 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498840..0x00498900 (TU 101, GAME).
 * - Semantics: encode_mcu_DC_refine (IJG libjpeg jcphuff). Syncs output cursor/count
 *   from cinfo->dest (+0x14) into entropy (+0x164), emits restart marker if due
 *   via fn_498560, emits 1 bit at position Al (+0x140) of each block's DC coeff
 *   via fn_498410, writes cursor/count back, and updates restart countdown (+0x44/+0x48).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 192/192 B (180 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Sub14 {
    int field_00;
    int field_04;
} Sub14;

typedef struct Sub164 {
    char pad0[0x10];
    int field_10;
    int field_14;
    char pad18[0x2c];
    int field_44;
    int field_48;
} Sub164;

typedef struct Obj498840 {
    char pad0[0x14];
    Sub14 *field_14;
    char pad18[0xa8];
    int field_c0;
    char padc4[0x44];
    int field_108;
    char pad10c[0x34];
    int field_140;
    char pad144[0x20];
    Sub164 *field_164;
} Obj498840;

extern void __fastcall fn_498560(Sub164 *sub, int arg);
extern void __fastcall fn_498410(Sub164 *sub, unsigned int value, int flag);

int __fastcall t_498840(Obj498840 *self, short **samples)
{
    Sub164 *sub;
    unsigned int shift;
    int i;

    sub = self->field_164;
    shift = self->field_140;
    sub->field_10 = self->field_14->field_00;
    sub->field_14 = self->field_14->field_04;

    if (self->field_c0 != 0 && sub->field_44 == 0) {
        fn_498560(sub, sub->field_48);
    }

    i = 0;
    if (self->field_108 > 0) {
        do {
            int t = **samples;
            fn_498410(sub, (short)(t >> shift), 1);
            i++;
            samples++;
        } while (i < self->field_108);
    }

    self->field_14->field_00 = sub->field_10;
    self->field_14->field_04 = sub->field_14;

    if (self->field_c0 != 0) {
        if (sub->field_44 == 0) {
            sub->field_44 = self->field_c0;
            sub->field_48 = (sub->field_48 + 1) & 7;
        }
        sub->field_44--;
    }

    return 1;
}
