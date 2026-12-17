/*
 * src/g00/t_40a590.c -- Clean C reconstruction of 0x0040a590 (94 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040a590..0x0040a5f0 (TU 0, GAME).
 * - Semantics: Cycles g_00a68fc2 to the next available bit (0..2) in g_004b5c58->flags
 *   starting from current limit, notifying fn_44a250(obj, i+1), or wrapping to 0 if none.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct State_40a590 {
    unsigned char pad[0x14];
    unsigned char flags;
} State_40a590;

extern State_40a590 *g_004b5c58;
extern short g_00a68fc2;
extern void __fastcall fn_44a250(void *obj, int val);

void __fastcall t_40a590(void *obj)
{
    State_40a590 *p = g_004b5c58;
    int limit = g_00a68fc2;
    int i;
    for (i = 0; i <= 2; i++) {
        if (limit <= i && (p->flags & (1 << i))) {
            g_00a68fc2 = (short)(i + 1);
            fn_44a250(obj, i + 1);
            break;
        }
    }
    if (i > 2) {
        g_00a68fc2 = 0;
        fn_44a250(obj, 0);
    }
}
