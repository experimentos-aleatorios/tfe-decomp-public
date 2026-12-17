/*
 * probes/r_401400/READABLE.c -- Clean C reconstruction of 0x00401400
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00401400..0x00401500 (249 B code / 256 B span, TU 0).
 * - Semantics: Converts the point reported by fn_4013f0 into 128-pixel tile
 *   coordinates. Depending on the two flag bytes in the object, it snaps the
 *   tile position to a zero origin or to the reference position held by
 *   g_004b5c58, then asks fn_401340 to move to the resulting pixel position.
 *   Returns 1 when no movement is needed and 0 after a move (or when idle).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 256/256 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj401400 {
    unsigned char pad0[0x94];
    unsigned char flag94;
    unsigned char flag95;
} Obj401400;

typedef struct RefObj401400 {
    unsigned char pad0[8];
    short tile;
} RefObj401400;

extern void __fastcall fn_4013f0(short *x, short *y);
extern void __fastcall fn_401340(short x, short y);
extern RefObj401400 *g_004b5c58;

unsigned char __fastcall t_401400(Obj401400 *self)
{
    short x;
    short y;

    fn_4013f0(&x, &y);
    x = (short)(x / 128);
    y = (short)(y / 128);

    if (self->flag94) {
        RefObj401400 *ref = g_004b5c58;

        if (x == ref->tile) {
            return 1;
        }

        x = (short)(x + 5);
        y = (short)(y + 5);

        if (x >= ref->tile) {
            x = ref->tile;
        }
        if (y >= ref->tile) {
            y = ref->tile;
        }

        fn_401340((short)((x << 7) - 1), (short)((y << 7) - 1));
        return 0;
    }

    if (self->flag95) {
        if (x == 0) {
            return 1;
        }

        x = (short)(x - 3);
        y = (short)(y - 3);

        if (x <= 0) {
            x = 0;
        }
        if (y <= 0) {
            y = 0;
        }

        if (x != 0) {
            fn_401340((short)((x << 7) - 1), (short)((y << 7) - 1));
        } else {
            fn_401340(0, 0);
        }
        return 0;
    }

    return 0;
}
