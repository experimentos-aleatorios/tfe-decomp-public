/*
 * probes/r_423fb0/READABLE.c -- Clean C reconstruction of 0x00423fb0 (117 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00423fb0..0x00423fd0 (GAME, TU 12); __fastcall with
 *   (unused ECX slot, obj in EDX, arg3 and packed on stack; ret $0x8).
 * - Semantics: stores the current global primitive/object pointer (0x00a31a04)
 *   into obj->f10. If non-null, initializes a 9-type PS1-style primitive:
 *   low/high palette bytes are split from `packed`, the table index is
 *   `packed >> 16`, and a per-index value is loaded from g_00a30b5c.
 *   Sets fields 0x3c/0x3e to 0x60/0x20, copies arg3 into 0x44, and calls
 *   fn_44f5f0(obj->f10->target, 0), storing its short result at 0x36.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B span, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct GlobalNode {
    int   unused0;   /* +0x00 */
    void *target;    /* +0x04 */
} GlobalNode;

typedef struct Obj423fb0 {
    short f0;             /* +0x00 */
    short _pad02;         /* +0x02 */
    short f4;             /* +0x04 */
    short f6;             /* +0x06 */
    int   f8;             /* +0x08 */
    int   fc;             /* +0x0c */
    GlobalNode *f10;      /* +0x10 */
    unsigned char _pad14[0x22]; /* +0x14..+0x35 */
    short f36;            /* +0x36 */
    short _pad38;         /* +0x38 */
    short _pad3a;         /* +0x3a */
    short f3c;            /* +0x3c */
    short f3e;            /* +0x3e */
    int   _pad40;         /* +0x40 */
    int   f44;            /* +0x44 */
} Obj423fb0; /* sizeof == 0x48 */

extern GlobalNode *g_00a31a04;
extern int g_00a30b5c[];
extern short __fastcall fn_44f5f0(void *p, int unused);

void __fastcall t_423fb0(int unused0, Obj423fb0 *obj, int arg3, int packed)
{
    int idx;
    int lo;
    int hi;

    (void)unused0;

    idx = packed >> 16;
    lo = packed & 0xff;
    hi = (packed >> 8) & 0xff;

    obj->f10 = g_00a31a04;

    if (g_00a31a04 != 0) {
        obj->f0 = 9;
        obj->f4 = (short)lo;
        obj->f6 = (short)hi;
        obj->f8 = g_00a30b5c[idx];
        obj->fc = 0;
        obj->f44 = arg3;
        obj->f3c = 0x60;
        obj->f3e = 0x20;
        obj->f36 = fn_44f5f0(obj->f10->target, 0);
    }
}
