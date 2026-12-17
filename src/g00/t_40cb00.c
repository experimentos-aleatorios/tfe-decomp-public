/*
 * probes/r_40cb00/READABLE.c -- Clean C reconstruction of PC.EXE @ 0x0040cb00.
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040cb00 (TU 0, GAME region; 121 B code / 128 B span).
 * - Signature: __fastcall object pointer in ECX, opaque second argument in EDX;
 *   returns 1 when the object/animation state passes all checks, otherwise 0.
 * - Semantics: Requires object flag 0x01; queries fn_445950 by the object's
 *   16-bit index; requires the second argument and absence of flag 0x02; if the
 *   byte at object offset 0x307 is set, requires bit 0x1000 in the indexed
 *   AnimInfo table g_00a2fa00. Acceptance is then true for a null result, a
 *   nonzero AnimResult field at 0x64, or AnimResult field at 0x7a & 0x5c0.
 * - Structs below model only the touched fields; the pad arrays preserve the
 *   original field offsets. g_00a2fa00 exports the table pointer at VA 0x00a2fa00.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: built=128 B, target code=121 B, span=128 B, differing=0,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct GameObject {
    unsigned char pad0[0x248];
    unsigned char flags;
    unsigned char pad1[0x2bc - 0x249];
    short index;
    unsigned char pad2[0x307 - 0x2be];
    unsigned char flag307;
} GameObject;

typedef struct AnimInfo {
    unsigned char pad0[8];
    short flags;
    unsigned char pad1[26];
} AnimInfo;

typedef struct AnimResult {
    unsigned char pad0[0x64];
    short field64;
    unsigned char pad1[0x7a - 0x66];
    short field7a;
} AnimResult;

extern AnimInfo *g_00a2fa00;
extern AnimResult * __fastcall fn_445950(short index);

int __fastcall t_40cb00(GameObject *obj, void *other)
{
    AnimResult *result;
    int accepted = 0;

    if (obj->flags & 0x01) {
        result = fn_445950(obj->index);
        if (other != 0 && !(obj->flags & 0x02) &&
            (!obj->flag307 || (g_00a2fa00[obj->index].flags & 0x1000))) {
            if (!result || result->field64 || (result->field7a & 0x5c0)) {
                accepted = 1;
                return accepted;
            }
        }
    }

    return accepted;
}
