/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044cf50..0x0044cf90 (63 B code, 64 B span).
 * - Semantics: If global flags at 0xa5c7b4 have bit 0x1000 set and the entity
 *   pointer is non-null, read its signed short index at +0x2bc, look up the
 *   record in the table at 0xa2fa00 (stride 0x24), and compare bits 4-9 of
 *   the dword at +4 with byte 0xa5c7d0; on mismatch set bit 0x20 in 0xa5c7b5.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B (63 B code), 0 differing bytes, 4 relocs;
 *   lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct Rec44 {
    unsigned char pad0[4];
    unsigned int flags;
    unsigned char pad8[28];
} Rec44; /* sizeof == 0x24 */

typedef struct Ctx44 {
    unsigned char pad0[0x2bc];
    short idx;
} Ctx44;

extern unsigned int g_00a5c7b4;
extern unsigned char g_00a5c7b5;
extern unsigned char g_00a5c7d0;
extern Rec44 *g_00a2fa00;

void __fastcall t_44cf50(Ctx44 *ctx)
{
    if ((short)(g_00a5c7b4 & 0x1000) && ctx) {
        unsigned int v = g_00a2fa00[ctx->idx].flags;
        if (((v >> 4) & 0x3f) != g_00a5c7d0) {
            g_00a5c7b5 |= 0x20;
        }
    }
}
