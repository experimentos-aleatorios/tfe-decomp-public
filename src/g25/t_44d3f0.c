/*
 * probes/r_44d3f0/READABLE.c -- Clean C reconstruction of 0x0044d3f0 (294 B code / 304 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d3f0..0x0044d520 (TU 25, GAME). 1 direct caller.
 * - Semantics: Checks entity flags at +0x248 against 0x12080000 and fn_449680(self); if true,
 *   sets flag 0x8000 in +0x24c, packs scaled position (-field_200>>8, field_204>>4, field_208>>8)
 *   into a 4-short stack array, spawns three effects via fn_424b60 (types 0x25, 7 with pos[3]=4,
 *   and 0x1a), triggers sound/event via fn_42e740(g_00a37c40, 0x2666, 0, self), and calls
 *   fn_433f00 and fn_44d2b0. Next checks +0x248 & 0x02000000 with +0x24c & 0x21000000 clear:
 *   latches +0x24c |= 0x40000000 and timestamp +0x284 = g_004c6538 on first entry, or calls
 *   fn_44d2b0 once (g_004c6538 - field_284) exceeds 100 ticks.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 294/294 code B (304 B span), 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entity {
    unsigned char pad0[0x200];
    int field_200;
    int field_204;
    int field_208;
    unsigned char pad1[0x3c];
    int field_248;
    int field_24c;
    int pad_250;
    int field_254;
    unsigned char pad2[0x2c];
    int field_284;
} Entity;

extern int g_004c6538;
extern short g_00a37c40;

extern int __fastcall fn_449680(Entity *self);
extern void __fastcall fn_424b60(short *pos, int a, int b, int c);
extern void __fastcall fn_42e740(int slot, int a, int b, Entity *c);
extern void __fastcall fn_433f00(Entity *self);
extern void __fastcall fn_44d2b0(Entity *self);

void __fastcall t_44d3f0(Entity *self)
{
    short pos[4];

    if ((self->field_248 & 0x12080000) && fn_449680(self)) {
        self->field_24c |= 0x8000;
        pos[0] = (short)(-(self->field_200 >> 8));
        pos[1] = (short)(self->field_204 >> 4);
        pos[2] = (short)(self->field_208 >> 8);
        fn_424b60(pos, 0x25, self->field_254, 0);
        pos[3] = 4;
        fn_424b60(pos, 7, self->field_254, 0);
        fn_424b60(pos, 0x1a, self->field_254, 0);
        fn_42e740(g_00a37c40, 0x2666, 0, self);
        fn_433f00(self);
        fn_44d2b0(self);
    }

    if ((self->field_248 & 0x02000000) && !(self->field_24c & 0x21000000)) {
        if (!(self->field_24c & 0x40000000)) {
            self->field_24c |= 0x40000000;
            self->field_284 = g_004c6538;
            return;
        }
        if (g_004c6538 - self->field_284 > 100) {
            fn_44d2b0(self);
        }
    }
}
