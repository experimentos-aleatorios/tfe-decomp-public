/*
 * probes/r_40a3f0/cand.c -- Clean C reconstruction of 0x0040a3f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040a3f0 (274 B code / 288 B span), TU 0, GAME.
 * - Semantics: Input/state gate for a player object. Rejected (returns 0) when the
 *   object is busy (byte_2f1 != 0), when flag bit 0x80 of flags_2e8 is set, or when
 *   the global input-mode byte g_00a68fc4 has bit 0x02 set. Depending on the
 *   two-byte key state g_00a68fc0 it polls fn_448a30 for key 0x1c (plain) or
 *   key 0x1d (action) and updates the charge globals g_00a366d8 / g_00a366d9,
 *   clearing the key state word g_00a68fc6 and calling fn_434a60 on release.
 * - Returns: 0 = rejected, 1 = accepted/handled, 2 = action released.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj40a3f0 {
    unsigned char pad0[0x2e8];
    unsigned char flags_2e8;        /* 0x2e8 */
    unsigned char pad2e9[0x2f1 - 0x2e9];
    unsigned char byte_2f1;         /* 0x2f1 */
    unsigned char byte_2f2;         /* 0x2f2 */
} Obj40a3f0;

extern unsigned char  g_00a366d8;
extern unsigned char  g_00a366d9;
extern unsigned short g_00a68fc0;
extern unsigned char  g_00a68fc4;
extern unsigned short g_00a68fc6;

extern int  __fastcall fn_448a30(int key);
extern void __fastcall fn_434a60(Obj40a3f0 *obj, int arg);

int __fastcall t_40a3f0(Obj40a3f0 *obj)
{
    unsigned char al;
    unsigned char cl;

    if (obj->byte_2f1 != 0)
        goto reject;
    if (obj->flags_2e8 & 0x80)
        goto reject;
    if (g_00a68fc4 & 2)
        goto reject;

    if (g_00a68fc0 == 0x15 || g_00a68fc0 == 1) {
        cl = 0xF0;
        if (fn_448a30(0x1d) != 0) {
            if (obj->byte_2f2 < 2 && g_00a366d9 == 0 && g_00a366d8 == 0)
                g_00a366d8 = cl;
            if (g_00a366d8 == cl) {
                g_00a366d9++;
                if (g_00a366d9 > 0x28) {
                    g_00a366d9 = 0x28;
                    g_00a366d8 = 0;
                }
                return 1;
            }
            if (g_00a366d9 != 0)
                goto reject;
            g_00a366d8 += 8;
            return 1;
        } else {
            al = g_00a366d8;
            g_00a68fc6 = 0;
            g_00a366d9 = 0;
            if (al != 0) {
                fn_434a60(obj, 0);
                return 2;
            }
            goto reject;
        }
    }

    if (obj->byte_2f2 < 2)
        g_00a366d8 = 0;
    if (fn_448a30(0x1c) == 0)
        goto reject;
    g_00a68fc6 = 0;
    fn_434a60(obj, 0);
    return 1;

reject:
    return 0;
}
