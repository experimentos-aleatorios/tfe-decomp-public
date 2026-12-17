/*
 * src/g11/t_415c10.c -- Clean C reconstruction of 0x00415c10 (74 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00415c10..0x00415c60 (TU 11, GAME).
 * - Semantics: Iterates g_00a312e4[0..431]. For each non-null object with field4 != 0,
 *   (mask & 0x08), and (state & 0x81) == 0x81, clears bit 0x80 and calls fn_418ae0(q, 0x26, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj_415c10 {
    int field0;
    int field4;
    unsigned char pad08[0x1c];
    unsigned char mask;
    unsigned char pad25[7];
    unsigned char state;
} Obj_415c10;

extern Obj_415c10 *g_00a312e4[432];
extern void __fastcall fn_418ae0(Obj_415c10 *p, int code, int zero);

int __fastcall t_415c10(void)
{
    int i;
    for (i = 0; i < 432; i++) {
        Obj_415c10 *q = g_00a312e4[i];
        if (q && q->field4 && (q->mask & 8)) {
            unsigned char st = q->state;
            if ((st & 1) && (st & 0x80)) {
                q->state = (unsigned char)(st & 0x7f);
                fn_418ae0(q, 0x26, 0);
            }
        }
    }
    return 1;
}
