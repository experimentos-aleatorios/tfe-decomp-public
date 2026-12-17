/*
 * probes/r_449410/READABLE.c -- Clean C reconstruction of 0x00449410
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00449410..0x0044949f (143 B code / 144 B span, TU 24, GAME)
 * - Semantics: Iterates 40-entry object pointer table at g_00a30b5c.
 *   For each non-null object: sets field_18 from g_004c6560, indexes
 *   g_00a30c00 by byte field_2f2 (stride 0x20) to set field_20, calls
 *   fn_4494a0, copies g_004c6538 into fields 0x26c/0x324/0x32c/0x334,
 *   clears bit 3 of field_248, calls fn_410d20, then clears field_20.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj449410 {
    char pad0[0x18];
    int field_18;             /* 0x18 */
    char pad1c[0x04];
    int field_20;             /* 0x20 */
    char pad24[0x224];
    unsigned int field_248;   /* 0x248 */
    char pad24c[0x20];
    int field_26c;            /* 0x26c */
    char pad270[0x82];
    unsigned char field_2f2;  /* 0x2f2 */
    char pad2f3[0x31];
    int field_324;            /* 0x324 */
    char pad328[0x04];
    int field_32c;            /* 0x32c */
    char pad330[0x04];
    int field_334;            /* 0x334 */
} Obj449410;

typedef struct Tbl449410 {
    int field_0;              /* 0x00 */
    char pad4[0x1c];          /* stride 0x20 */
} Tbl449410;

extern Obj449410 *g_00a30b5c[40];
extern Tbl449410 g_00a30c00[];
extern int g_004c6560;
extern int g_004c6538;

extern void __fastcall fn_4494a0(Obj449410 *obj);
extern void __fastcall fn_410d20(Obj449410 *obj);

void __fastcall t_449410(void)
{
    Obj449410 **p;
    int zero;
    unsigned int mask;

    zero = 0;
    mask = 0xfffffff7u;
    for (p = g_00a30b5c; (int)p < (int)(g_00a30b5c + 40); p++) {
        Obj449410 *obj = *p;
        if (obj != 0) {
            unsigned int idx;
            obj->field_18 = g_004c6560;
            idx = (unsigned int)obj->field_2f2;
            obj->field_20 = g_00a30c00[idx].field_0;
            fn_4494a0(obj);
            obj->field_26c = g_004c6538;
            obj->field_324 = g_004c6538;
            obj->field_32c = g_004c6538;
            obj->field_334 = g_004c6538;
            obj->field_248 &= mask;
            fn_410d20(obj);
            obj->field_20 = zero;
        }
    }
}
