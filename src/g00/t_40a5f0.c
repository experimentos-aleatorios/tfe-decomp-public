/*
 * probes/r_40a5f0/cand.c -- Clean C reconstruction of 0x0040a5f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040a5f0..0x0040a75b (363 B code, 368 B span).
 * - Semantics: Input/action handler. Checks global gate byte and object state
 *   flags, queries input via fn_448a30, updates control flags/word at
 *   0xa68fc4/0xa68fc6, and may dispatch fn_42afe0 + fn_40a590/fn_40a510.
 * - Returns 1 if an action was handled, 0 otherwise.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 */

typedef struct Obj40a5f0 {
    unsigned char pad_000[0x24c];
    unsigned int  flags_24c;        /* +0x24c */
    unsigned char pad_250[0x2f2 - 0x250];
    unsigned char byte_2f2;         /* +0x2f2 */
    unsigned char pad_2f3[0x302 - 0x2f3];
    unsigned char byte_302;         /* +0x302 */
    unsigned char pad_303[0x305 - 0x303];
    unsigned char byte_305;         /* +0x305 */
    unsigned char pad_306[0x309 - 0x306];
    unsigned char byte_309;         /* +0x309 */
    unsigned char byte_30a;         /* +0x30a */
} Obj40a5f0;

extern unsigned char  g_00a366d8;
typedef struct HudState {
    short flags;
    unsigned short cnt;
    unsigned short pad4;
    unsigned short lim;
} HudState;
extern HudState g_00a68fc4;

extern int  __fastcall fn_448a30(int code);
extern void __fastcall fn_42afe0(void);
extern void __fastcall fn_40a590(Obj40a5f0 *obj);
extern void __fastcall fn_40a510(Obj40a5f0 *obj);

unsigned char __fastcall t_40a5f0(Obj40a5f0 *obj)
{
    unsigned char gate;

    gate = g_00a366d8;
    g_00a68fc4.lim = 0x3c;

    if (gate != 0) {
        return 0;
    }

    if (obj->byte_309 == 0x40) {
        return 0;
    }
    if (obj->byte_30a == 0x41) {
        return 0;
    }

    if (fn_448a30(0x23)) {
        g_00a68fc4.lim = 0x50;
    }

    if (fn_448a30(0x26)) {
        if (g_00a68fc4.flags & 2) {
            if (g_00a68fc4.flags & 4) {
                g_00a68fc4.cnt++;
            } else {
                g_00a68fc4.cnt = 0;
            }
            g_00a68fc4.flags |= 4;
        } else {
            g_00a68fc4.flags |= 6;
            g_00a68fc4.cnt = 0;
        }
        return 1;
    }

    if (fn_448a30(0x27)) {
        if (g_00a68fc4.flags & 2) {
            if (g_00a68fc4.flags & 4) {
                g_00a68fc4.cnt = 0;
            } else {
                g_00a68fc4.cnt++;
            }
            g_00a68fc4.flags &= ~4;
        } else {
            g_00a68fc4.flags |= 2;
            g_00a68fc4.cnt = 0;
        }
        return 1;
    }

    if (obj->byte_2f2 < 2) {
        if (obj->byte_305 == 0 || obj->byte_305 == 0x14) {
            if (obj->byte_309 == 0 && obj->byte_302 == 0 &&
                (obj->flags_24c & 0x80400000u) == 0) {
                if (fn_448a30(0x24)) {
                    fn_42afe0();
                    fn_40a590(obj);
                    return 1;
                }
                if (fn_448a30(0x25)) {
                    fn_42afe0();
                    fn_40a510(obj);
                    return 1;
                }
            }
        }
    }

    return 0;
}
