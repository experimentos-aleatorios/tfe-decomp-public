/*
 * probes/r_484ad0/READABLE.c -- Clean C reconstruction of 0x00484ad0 (70 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00484ad0..0x00484b20 (TU 83, 70 B code + 10 B align nop).
 * - Semantics: For a given object and integer value, walks two 4-entry pointer
 *   arrays at +0x40 and +0x50/+0x60. For each non-null pointer in +0x40, stores
 *   value at pointee+0x80. For each index 0..3, checks the paired pointers at
 *   +0x50[i] and +0x60[i] and stores value at pointee+0x114 when non-null.
 * - Signature: __fastcall, ecx = self, edx = value.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B span, 70 B code, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Sub80 {
    char pad[0x80];
    int field_80;
} Sub80;

typedef struct Sub114 {
    char pad[0x114];
    int field_114;
} Sub114;

typedef struct Obj484ad0 {
    char pad0[0x40];
    Sub80 *a[4];    /* +0x40 */
    Sub114 *b0[4];  /* +0x50 */
    Sub114 *b1[4];  /* +0x60 */
} Obj484ad0;

void __fastcall t_484ad0(Obj484ad0 *self, int value)
{
    int i;
    Sub80 **pa;
    Sub114 **pb;

    pa = self->a;
    for (i = 4; i != 0; i--) {
        if (*pa != 0) {
            (*pa)->field_80 = value;
        }
        pa++;
    }

    pb = self->b1;
    for (i = 4; i != 0; i--) {
        if (pb[-4] != 0) {
            pb[-4]->field_114 = value;
        }
        if (*pb != 0) {
            (*pb)->field_114 = value;
        }
        pb++;
    }
}
