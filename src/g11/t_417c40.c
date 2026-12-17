/*
 * src/game/t_417c40.c -- Clean C reconstruction of 0x00417c40 (174 B code + 2 B align)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00417c40..0x00417cf2 (TU 11, GAME).
 * - Semantics: Allocates one game object, applies two incoming 16-bit angles,
 *   folds in a low nibble from the RNG helper, scales both angles by the
 *   signed scale factor (/128, truncation toward zero), initializes the
 *   embedded primitive array, then submits the object for drawing.
 * - Inputs (MSVC __fastcall): ecx = pointer to scale-holder pointer, edx = pool
 *   owner, then three stack args: delta pointer, angle pointer, draw-list pointer.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B span, 0 differing code bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct ScaleHolder {
    char pad0[0x2c];
    short scale;
} ScaleHolder; /* scale at +0x2c */

typedef struct GameObj {
    char pad0[4];
    short angle;
    char pad6[0x0e];
    short prims;
    short delta;
    char pad18[0x24];
    short angle2;
} GameObj; /* angle +0x04, prims +0x14, delta +0x16, angle2 +0x3c */

extern void *__fastcall fn_424b60(void *owner, int count, int color, int flags);
extern int __fastcall fn_418d80(void);
extern void __fastcall fn_42e740(void *list, int sort, int count, ScaleHolder **holder_ref);

void __fastcall t_417c40(ScaleHolder **holder_ref, void *owner, short *delta,
                         short *angle, void *list)
{
    GameObj *obj = fn_424b60(owner, 1, 0x808080, 0);

    if (obj != 0) {
        obj->delta -= *delta;
        obj->angle2 = *angle;
        obj->angle = *angle;
        obj->angle = (short)(obj->angle + (fn_418d80() & 0xf));

        if (*holder_ref != 0) {
            obj->angle = (short)((*holder_ref)->scale * obj->angle / 128);
            obj->angle2 = (short)((*holder_ref)->scale * obj->angle2 / 128);
        }

        fn_424b60(&obj->prims, 0x29, 0, 0);
        fn_42e740(list, 0x2666, 1, holder_ref);
    }
}
