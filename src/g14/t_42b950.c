/*
 * src/game/.../t_42b950.c -- Clean C reconstruction of 0x0042b950 (105 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042b950..0x0042b9b8 (TU 14, GAME).
 * - Semantics: Throttles an action to at most once per 2000 ticks: if the global
 *   tick counter g_004c6538 has advanced more than 0x7d0 since g_00a69010, records
 *   the new tick, invokes fn_424b60(self, 0xc, 0, 0xa09), then fn_42e740 with the
 *   signed word at g_00a37ca0 and constants 0x2666/2/0; if self->state <= 3, sets
 *   self->field_30a = 0x42 and self->field_30b = 0x7f. Returns 1 on action, else 0.
 * - Inputs: __fastcall self in ecx. Globals: g_004c6538, g_00a69010, g_00a37ca0.
 * - Callees: fn_424b60, fn_42e740.
 * - Verification: 105/112 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj {
    unsigned char pad0[0x2f2];
    unsigned char state;
    unsigned char pad1[0x17];
    unsigned char field_30a;
    unsigned char field_30b;
} Obj;

extern int g_004c6538;
extern int g_00a69010;
extern short g_00a37ca0;

extern void __fastcall fn_424b60(Obj *p, int a, int b, int c);
extern void __fastcall fn_42e740(int a, int b, int c, int d);

int __fastcall t_42b950(Obj *self)
{
    int delta = g_004c6538 - g_00a69010;

    if (delta > 0x7d0) {
        g_00a69010 = g_004c6538;
        fn_424b60(self, 0xc, 0, 0xa09);
        fn_42e740(g_00a37ca0, 0x2666, 2, 0);
        if (self->state <= 3) {
            self->field_30a = 0x42;
            self->field_30b = 0x7f;
        }
        return 1;
    }
    return 0;
}
