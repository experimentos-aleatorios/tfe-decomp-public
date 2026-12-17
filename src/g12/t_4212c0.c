/*
 * probes/r_4212c0/READABLE.c -- Clean C reconstruction of 0x004212c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004212c0..0x004213c3 (259 B code / 272 B span, TU 12).
 * - Semantics: Computes a byte value from an entity's type index (byte at +0x2F2)
 *   and a lookup table at 0x00A362D6 (stride 16). A local byte divisor starts at
 *   1 and becomes 2 if g_004c6560->byte2F2 > divisor and fn_430720(ent) succeeds.
 *   Global flags (*g_004b5c58 & 0x02800000) and entity flags (ent->flags250:
 *   0x100000 / 0x80000) select among flags|0xFF, table>>1, table/divisor,
 *   0xAA, (table-table/3)/2 and (table-table/3)/divisor.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py RESULT: PASS (differing=0), lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Entity4212c0 {
    unsigned char pad0[0x250];
    unsigned int flags250;
    unsigned char pad254[0x9e];
    unsigned char type2F2;
} Entity4212c0;

typedef struct Global6560 {
    unsigned char pad0[0x2f2];
    unsigned char byte2F2;
} Global6560;

extern Global6560 *g_004c6560;
extern unsigned int *g_004b5c58;
extern unsigned char g_00a362d6[];
extern int __fastcall fn_430720(Entity4212c0 *ent);

unsigned char __fastcall t_4212c0(Entity4212c0 *ent)
{
    unsigned char divisor = 1;

    if (g_004c6560->byte2F2 > divisor) {
        if (fn_430720(ent) != 0) {
            divisor = 2;
        }
    }

    if (*g_004b5c58 & 0x02800000) {
        if (ent->flags250 & 0x100000) {
            return (unsigned char)(ent->flags250 | 0xff);
        }
        if (ent->flags250 & 0x80000) {
            unsigned char v = g_00a362d6[ent->type2F2 * 16];
            return v >> 1;
        }
        {
            int v = g_00a362d6[ent->type2F2 * 16];
            return v / divisor;
        }
    }

    if (ent->flags250 & 0x100000) {
        return 0xaa;
    }
    if (ent->flags250 & 0x80000) {
        int v = g_00a362d6[ent->type2F2 * 16];
        return (v - v / 3) / 2;
    }
    {
        int v = g_00a362d6[ent->type2F2 * 16];
        return (v - v / 3) / divisor;
    }
}
