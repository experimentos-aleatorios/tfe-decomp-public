/*
 * probes/r_4149a0/READABLE.c -- Clean C reconstruction of 0x004149a0 (135 B code / 144 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004149a0..0x00414a2f (TU 11, GAME).
 * - Semantics: Reads a signed short limit from g_00a36632. Computes idx = (int)(ecx & 0x0fff).
 *   If idx >= limit, returns. Otherwise conditionally sets flag bits on g_00a2fa00[idx].flags:
 *     - if (ecx < limit): OR 0x00400800
 *     - if (ecx & 0x8000): OR 0x00000800
 *     - if (ecx & 0x4000): OR 0x00400000
 *     - if (ecx & 0x2000): OR 0x00000400
 *     - if (ecx & 0x1000): OR 0x00080000
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 135/144 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Rec {
    unsigned int flags;
    unsigned char pad[32];
} Rec; /* sizeof == 0x24 */

extern short g_00a36632;
extern Rec *g_00a2fa00;

void __fastcall t_4149a0(int value)
{
    int idx = value & 0x0fff;
    int limit = g_00a36632;

    if (idx >= limit)
        return;

    if (value < limit) {
        g_00a2fa00[idx].flags |= 0x00400800;
    }

    if (value & 0x8000) {
        g_00a2fa00[idx].flags |= 0x00000800;
    }
    if (value & 0x4000) {
        g_00a2fa00[idx].flags |= 0x00400000;
    }
    if (value & 0x2000) {
        g_00a2fa00[idx].flags |= 0x00000400;
    }
    if (value & 0x1000) {
        g_00a2fa00[idx].flags |= 0x00080000;
    }
}
