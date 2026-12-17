/*
 * PORT NOTES (r_4274f0 / TU 13):
 * - Tick/update handler for an entity/effect state machine (`self`):
 *   - When countdown `field_3c == 0`:
 *     - If `field_40 == 0`: triggers sound `fn_42e740(g_00a37cce, 0x2666, 0, self->obj)`,
 *       spawns two `0x0e` sub-objects via `fn_424b60(0, 0x0e, 0xe0, self->obj->field_2f3)`
 *       with yaw `-g_00a5c66a` and `+0x400` / `-0x400` (`0xfc00`) offsets, clears
 *       `self->field_0 = 0`, and returns early.
 *     - Otherwise (`field_40 != 0`): loops 3 times spawning `0x11` objects (adjusting
 *       `field_6 -= 4` when `field_40 == 4`, and linking `field_3a = p2->field_2a + 1`
 *       from a `0x0e`/`0xc0` spawn), resets `field_3c = (fn_418dd0() & 7) + 1`, and
 *       decrements `field_40`.
 *   - Always decrements `field_3c` before returning (unless early-returned above).
 */

typedef struct Obj4274f0 {
    char pad0[0x2f3];
    unsigned char field_2f3;
} Obj4274f0;

typedef struct Self4274f0 {
    short field_0;
    char pad2[0x06];
    Obj4274f0 *obj;
    char padC[0x30];
    short field_3c;
    char pad3E[0x02];
    int field_40;
} Self4274f0;

typedef struct Alloc4274f0 {
    char pad0[0x06];
    short field_6;
    char pad8[0x14];
    short field_1c;
    short field_1e;
    short field_20;
    char pad22[0x08];
    short field_2a;
    char pad2C[0x0e];
    short field_3a;
} Alloc4274f0;

extern int __fastcall fn_418dd0(void);
extern Alloc4274f0 *__fastcall fn_424b60(int a, int b, int c, int d);
extern void __fastcall fn_42e740(int slot, int a, int b, Obj4274f0 *c);

extern short g_00a37cce;
extern short g_00a5c66a;

void __fastcall t_4274f0(Self4274f0 *self) {
    if (self->field_3c == 0) {
        if (self->field_40 == 0) {
            Alloc4274f0 *p;
            fn_42e740((int)g_00a37cce, 0x2666, 0, self->obj);
            p = fn_424b60(0, 0x0e, 0xe0, self->obj->field_2f3);
            if (p != 0) {
                p->field_1c = 0;
                p->field_1e = (short)(-g_00a5c66a);
                p->field_20 = 0x400;
            }
            p = fn_424b60(0, 0x0e, 0xe0, self->obj->field_2f3);
            if (p != 0) {
                p->field_1c = 0;
                p->field_1e = (short)(-g_00a5c66a);
                p->field_20 = (short)0xfc00;
            }
            self->field_0 = 0;
            return;
        } else {
            int count = 3;
            do {
                Alloc4274f0 *p1 = fn_424b60(0, 0x11, 0, self->obj->field_2f3);
                if (p1 != 0) {
                    Alloc4274f0 *p2;
                    if (self->field_40 == 4) {
                        p1->field_6 -= 4;
                    }
                    p2 = fn_424b60(0, 0x0e, 0xc0, self->obj->field_2f3);
                    if (p2 != 0) {
                        p1->field_3a = (short)(p2->field_2a + 1);
                    }
                }
            } while (--count != 0);
            self->field_3c = (short)((fn_418dd0() & 7) + 1);
            self->field_40--;
        }
    }
    self->field_3c--;
}
