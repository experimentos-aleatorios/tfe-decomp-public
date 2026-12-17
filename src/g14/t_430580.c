/*
 * probes/r_430580/READABLE.c -- Clean C reconstruction of 0x00430580..0x004305e0 (89 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00430580..0x004305e0 (89 B code / 96 B span, merged census rows
 *   0x00430580 [16 B] + 0x00430590 [80 B], TU 14, GAME).
 * - Semantics: When actor->flags_248 bit 0 is set, g_00a68fcc == 0, and more than 1000 ms
 *   have elapsed since actor->timer_27c, updates actor->timer_27c = g_004c6538 and plays
 *   randomly either g_00a37c80 or g_00a37ccc via fn_42e740(..., 0x2666, 0, actor).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B merged span (89 B code), 0 differing bytes, 6/6 relocs exact,
 *   lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Actor430580 {
    unsigned char pad_00[0x248];
    unsigned int flags_248;
    unsigned char pad_24c[0x30];
    int timer_27c;
} Actor430580;

extern int g_004c6538;
extern short g_00a37c80;
extern short g_00a37ccc;
extern short g_00a68fcc;

extern int __fastcall fn_418d80(void);
extern void __fastcall fn_42e740(int sound_id, int vol, int pan, Actor430580 *actor);

void __fastcall t_430580(Actor430580 *actor)
{
    if ((actor->flags_248 & 1) && g_00a68fcc == 0) {
        if (g_004c6538 - actor->timer_27c > 1000) {
            actor->timer_27c = g_004c6538;
            if (fn_418d80() & 1) {
                fn_42e740(g_00a37c80, 0x2666, 0, actor);
            } else {
                fn_42e740(g_00a37ccc, 0x2666, 0, actor);
            }
        }
    }
}
