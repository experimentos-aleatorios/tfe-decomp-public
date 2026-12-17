/*
 * probes/r_444a10/READABLE.c -- Clean C reconstruction of 0x00444a10
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00444a10..0x00444a46 (54 B code, 64 B span incl. padding).
 * - Calling convention: __fastcall (ecx = p, edx = dx, stack: delta, dy).
 * - Semantics: Subtracts `delta` (16-bit) from p->a/p->b/p->c (shorts at +0x02/+0x04/+0x06).
 *   If p->count != 0 and p->count > 0, loops `count` times from p + 0x0C, adding dx to
 *   word0 and dy to word1 of each 4-byte element.
 * - Struct shape inferred from disassembly (short fields). No external globals/callees.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck CLEAN, verify.py --plant PLANT OK.
 */

typedef struct ShapeRec {
    short pad0;  /* 0x00 */
    short a;     /* 0x02 */
    short b;     /* 0x04 */
    short c;     /* 0x06 */
    short pad8;  /* 0x08 */
    short count; /* 0x0A */
} ShapeRec;

void __fastcall t_444a10(ShapeRec *p, short dx, short delta, short dy)
{
    int count;

    p->a -= delta;
    p->b -= delta;
    p->c -= delta;

    count = p->count;
    if (count != 0) {
        p = (ShapeRec *)((char *)p + 0x0c);
        if (count > 0) {
            do {
                ((short *)p)[0] += dx;
                ((short *)p)[1] += dy;
                p = (ShapeRec *)((char *)p + 4);
                count--;
            } while (count != 0);
        }
    }
}
