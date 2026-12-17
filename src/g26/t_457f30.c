/*
 * probes/r_457f30/READABLE.c -- Clean C reconstruction of 0x00457f30 (293 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00457f30..0x00458055 (TU 26, GAME), MSVC 5.0 SP3
 *   CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Semantics: Per-voice (24 channels) mixer parameter update, iterating the
 *   channel bitmap held in arg->mask.  For every set bit:
 *     1. if flags & 0x80, the voice pointer slot g_00534988[i] is (re)bound
 *        from arg->ptr_1c (voice allocation / hand-off);
 *     2. unless flags & 0x03, or the voice pointer is NULL, or the voice is
 *        not marked active (voice->active at +0x100), or flags & 0x01 is
 *        clear, nothing else happens for this channel;
 *     3. otherwise two signed 14-bit level fields (+0x0a, +0x08) are clamped
 *        to 0x3fff, the louder of the two becomes `top`, and a balance ratio
 *        (a/top - b/top) is scaled by 16384.0f and truncated through the CRT
 *        __ftol helper to give `vol`, again clamped to 0x3fff;
 *     4. vol indexes the logarithmic volume table g_00524928 with
 *        (top * g_004b5e94) >> 7 (mixing-rate scaled volume), that table value
 *        is stored at voice+0x10c, vol/10 (decibels) at voice+0x110, and bit
 *        4 of g_00534928[i] marks the channel as updated.
 * - Inputs: ecx = voice-update descriptor (VoiceArg).  No return value.
 * - Globals: g_00534988[24] = per-channel voice pointers,
 *   g_00534928[24] = per-channel status/update flags, g_00524928 = log volume
 *   table, g_004b5e94 = mixing-rate scale, g_004aa2a8 = 16384.0f.
 * - Callees: 0x49cf90 (CRT __ftol, entered with the value already in ST(0),
 *   so the C source uses a plain `(int)` cast on a double expression).
 * - Notes on matching the code shape: the loop counter is `unsigned int` (so
 *   `shr %cl,%eax` is used for the bit test and the back-edge is `jb`), the
 *   clamped levels are `unsigned int` (so the x87 loads are FILDLL of a 64-bit
 *   sign-extended temporary and the compares are unsigned), and the balance
 *   term is written field_0a-first to reproduce the operand load order.
 * - Verification: 304 B built vs 304 B span (293 B code + 11 B nop pad),
 *   0 differing bytes, 9 relocations, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct VoiceArg {
    unsigned int mask;         /* +0x00 channel enable bitmap */
    unsigned int flags;        /* +0x04 update flags          */
    short field_08;            /* +0x08 level (right/pan)     */
    short field_0a;            /* +0x0a level (left/pan)      */
    unsigned char pad_0c[0x10];/* +0x0c..+0x1b                */
    void *ptr_1c;              /* +0x1c new voice object      */
} VoiceArg;

typedef struct Voice {
    unsigned char pad_000[0x100];
    int active;                /* +0x100 voice-in-use flag */
    unsigned char pad_104[0x08];
    int field_10c;             /* +0x10c table volume      */
    int field_110;             /* +0x110 level in decibels */
} Voice;

extern Voice *g_00534988[24];  /* per-channel voice pointers */
extern int g_00534928[24];     /* per-channel status flags   */
extern int g_00524928[];       /* logarithmic volume table   */
extern int g_004b5e94;         /* mixing-rate scale          */
extern const float g_004aa2a8; /* 16384.0f                   */

void __fastcall t_457f30(VoiceArg *arg)
{
    unsigned int i;

    for (i = 0; i < 24; i++) {
        Voice *v;
        unsigned int a, b, top;
        int vol;

        if (!((arg->mask >> i) & 1))
            continue;
        if (arg->flags & 0x80)
            g_00534988[i] = (Voice *)arg->ptr_1c;
        if (!(arg->flags & 3))
            continue;
        v = g_00534988[i];
        if (v == 0)
            continue;
        if (v->active == 0)
            continue;
        if (!(arg->flags & 1))
            continue;

        a = arg->field_0a;
        b = arg->field_08;
        if (a > 0x3fff)
            a = 0x3fff;
        if (b > 0x3fff)
            b = 0x3fff;
        top = (a > b) ? a : b;

        vol = (int)(((double)a / (double)top - (double)b / (double)top)
                    * (double)g_004aa2a8);
        if (vol > 0x3fff)
            vol = 0x3fff;

        v->field_10c = g_00524928[(top * g_004b5e94) >> 7];
        g_00534988[i]->field_110 = vol / 10;
        g_00534928[i] |= 0x10;
    }
}
