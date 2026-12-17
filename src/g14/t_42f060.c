/*
 * probes/r_42f060/READABLE.c -- Clean C reconstruction of 0x0042f060 (54 B + 10 B align = 64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042f060..0x0042f096 (TU 14, GAME).
 * - Semantics: __fastcall leaf computing squared distance between two objects in 2D fixed-point
 *   space. Returns 0 if second argument (edx) is null. Otherwise subtracts the fields at +0x200
 *   and +0x208 (x, y) of both objects, arithmetic-shifts each difference right 8 bits, and
 *   returns (dx>>8)^2 + (dy>>8)^2.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 54/54 B code, 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj {
    int pad0[0x200 / 4];
    int x;          /* 0x200 */
    int pad1;       /* 0x204 */
    int y;          /* 0x208 */
} Obj;

int __fastcall t_42f060(Obj *a, Obj *b)
{
    int dx;
    int ax;

    if (b == 0)
        return 0;

    ax = b->x - a->x;
    dx = b->y - a->y;
    ax >>= 8;
    dx >>= 8;
    return ax * ax + dx * dx;
}
