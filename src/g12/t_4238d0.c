/*
 * probes/r_4238d0/READABLE.c -- Clean C reconstruction of 0x004238d0 (46 B + 2 B align = 48 B)
 *
 * PORT NOTES:
 * - Target: VA 0x004238d0..0x004238fe (TU 12, GAME).
 * - Semantics: Reads global node pointer g_00a31a04 into obj->node (+0x10); if non-null, sets
 *   obj->mode (+0x00) to 0x14, then calls fn_44f5f0(obj->node->target (+0x04), 0) and stores
 *   its short result in obj->result (+0x36). First/last two params are unused by this routine.
 * - Callee: fn_44f5f0 (0x0044f5f0) returns a short derived from a chain of pointers.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 46/46 code B + 2 B alignment, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct GlobalNode {
    int   unused0;   /* +0x00 */
    void *target;     /* +0x04 */
} GlobalNode;

typedef struct TargetObj {
    short mode;          /* +0x00 */
    char  pad0[14];      /* +0x02..0x0f */
    GlobalNode *node;    /* +0x10 */
    char  pad1[34];      /* +0x14..0x35 */
    short result;        /* +0x36 */
} TargetObj;

extern GlobalNode *g_00a31a04;
extern short __fastcall fn_44f5f0(void *p, int unused);

void __fastcall t_4238d0(void *source, TargetObj *obj, int param1, int param2)
{
    (void)source;
    (void)param1;
    (void)param2;

    obj->node = g_00a31a04;
    if (g_00a31a04 != 0) {
        obj->mode = 0x14;
        obj->result = fn_44f5f0(obj->node->target, 0);
    }
}

