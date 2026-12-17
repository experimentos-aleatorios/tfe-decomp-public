/*
 * probes/r_44f5c0/READABLE.c -- Clean C reconstruction of 0x0044f5c0 (43 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044f5c0..0x0044f5f0 (TU 26, GAME).
 * - Semantics: Returns a 16-bit value from the inner object at obj+0x38.
 *   If inner->flag0 (+0x00) is set, returns inner->sub14->value (+0x0e).
 *   Else if inner->flag1 (+0x01) is set, returns inner->sub18->value (+0x14).
 *   Null object/inner or cleared flag1 fall through to shared epilogue;
 *   the original leaves AX indeterminate on those paths.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN, verify.py PLANT OK.
 */

typedef struct Sub14 {
    unsigned char pad[0x0e];
    short value;                /* +0x0e */
} Sub14;

typedef struct Sub18 {
    unsigned char pad[0x14];
    short value;                /* +0x14 */
} Sub18;

typedef struct Inner {
    unsigned char flag0;        /* +0x00 */
    unsigned char flag1;        /* +0x01 */
    unsigned char pad2[0x12];
    Sub14 *sub14;               /* +0x14 */
    Sub18 *sub18;               /* +0x18 */
} Inner;

typedef struct Obj {
    unsigned char pad[0x38];
    Inner *inner;               /* +0x38 */
} Obj;

short __fastcall t_44f5c0(Obj *obj)
{
    Inner *inner;
    Sub14 *sub14;
    Sub18 *sub18;
    unsigned char flag0;

    if (obj != 0) {
        inner = obj->inner;
        if (inner != 0) {
            flag0 = inner->flag0;
            sub14 = inner->sub14;
            sub18 = inner->sub18;
            if (flag0 != 0) {
                return sub14->value;
            }
            if (inner->flag1 != 0) {
                return sub18->value;
            }
        }
    }
}
