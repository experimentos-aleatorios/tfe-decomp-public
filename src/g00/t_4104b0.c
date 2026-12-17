/* PORT NOTES:
 * - Target: PC.EXE VA 0x004104b0 (TU 0, GAME, 1168 B span).
 * - Per-slot playback tick: validates the slot entry, scales elapsed time by
 *   speed, applies the mode attenuation table, advances the position through
 *   the entry word list, then dispatches loop/completion/stop helpers.
 * - The +0x290 slot area overlays a 2-byte progress vector with the 4-byte
 *   per-slot flag vector, so a union mirrors the original layout.
 * - The whole body lives inside the "entry valid" test so the shared -1 exit
 *   is the function's final fallthrough block.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <stddef.h>

typedef struct SlotEntry {
    unsigned char pad00[2];
    unsigned char type;          /* +0x02 */
    unsigned char pad03[2];
    unsigned char speed;         /* +0x05 */
    unsigned char pad06[6];
    unsigned short *words;       /* +0x0c */
} SlotEntry;

typedef union SlotArea {
    unsigned short progress[0x26]; /* +0x290 */
    struct {
        unsigned char pad00[4];
        unsigned int flags[4];     /* +0x294 */
    } modes;
    struct {
        unsigned char pad00[0x0c];
        short field29c;            /* +0x29c */
        short field29e;            /* +0x29e */
        short field2a0;            /* +0x2a0 */
    } words;
    struct {
        unsigned char pad00[0x4a];
        short field2da;            /* +0x2da */
    } tail;
} SlotArea;

typedef struct Entity {
    unsigned char pad000[0x24];
    SlotEntry *slots[4];         /* +0x24 */
    unsigned char pad034[0x68];
    int field09c;                /* +0x09c */
    int field0a0;                /* +0x0a0 */
    unsigned char pad0a4[0x15c];
    int field200;                /* +0x200 */
    unsigned char pad204[4];
    int field208;                /* +0x208 */
    unsigned char pad20c[0x0c];
    short field218;              /* +0x218 */
    short field21a;              /* +0x21a */
    short field21c;              /* +0x21c */
    unsigned char pad21e[0x2a];
    unsigned int flags248;       /* +0x248 */
    unsigned char pad24c[4];
    unsigned int flags250;       /* +0x250 */
    unsigned char pad254[0x1c];
    int field270[4];             /* +0x270 */
    unsigned char pad280[0x10];
    SlotArea area;               /* +0x290 */
    unsigned char pad2dc[0x10];
    unsigned char field2ec;      /* +0x2ec */
    unsigned char pad2ed[5];
    unsigned char mode2f2;       /* +0x2f2 */
    unsigned char field2f3;      /* +0x2f3 */
    unsigned char pad2f4[0x0f];
    unsigned char field303;      /* +0x303 */
    unsigned char field304;      /* +0x304 */
    unsigned char field305;      /* +0x305 */
    unsigned char pad306[0x1e];
    int field324[2];             /* +0x324 */
    int field32c[2];             /* +0x32c */
    int field334[2];             /* +0x334 */
} Entity;

extern int g_004c6538;
extern int g_00a69280;
extern short g_00a37c42;
extern unsigned char g_00a362dc[];

extern int __fastcall fn_409af0(Entity *self);
extern int __fastcall fn_40cb00(Entity *self, int other);
extern void __fastcall fn_40cee0(Entity *self, int value, int arg, int code);
extern void __fastcall fn_40d030(SlotEntry *entry, int type);
extern void __fastcall fn_40d0d0(SlotEntry *entry, int value);
extern void __fastcall fn_40d350(Entity *self, int value, int base, int idx);
extern void __fastcall fn_40ddf0(Entity *self, int value, int idx);
extern void __fastcall fn_40f100(Entity *self);
extern void __fastcall fn_410c40(Entity *self);
extern void __fastcall fn_410d10(Entity *self);
extern void __fastcall fn_410d20(Entity *self);
extern void __fastcall fn_410f60(Entity *self, int idx);
extern void __fastcall fn_41e8b0(Entity *self);
extern void __fastcall fn_44d650(Entity *self);

int __fastcall t_4104b0(Entity *self, int idx)
{
    int sp14;
    int sp10;
    int sp18;
    int sp1c;
    SlotEntry *entry;
    int progress;
    int result;

    entry = self->slots[idx];
    if (idx == 0) {
        g_00a69280 = idx;
    }
    if (entry != NULL && entry->type != 1) {
        sp1c = entry->words[(unsigned char)entry->type - 1];
        sp14 = g_004c6538;
        if (self->area.modes.flags[idx] & 0x02000000u) {
            fn_410d20(self);
            return -1;
        }

        if (idx == 0) {
            fn_41e8b0(self);
        }

        sp18 = sp14 - self->field324[idx];
        sp10 = (unsigned char)entry->speed;
        progress = (sp18 % 100) * sp10 / 100 + (sp18 / 100) * sp10;
        sp18 = self->field334[idx] - self->field324[idx];
        result = (sp18 % 100) * sp10 / 100 + (sp18 / 100) * sp10;

        {
            if (g_00a362dc[((unsigned int)self->mode2f2) << 4] != 0x80) {
                sp10 = g_00a362dc[((unsigned int)self->mode2f2) << 4];
                progress = (progress % 128) * sp10 / 128 + (progress / 128) * sp10;
                result = (result % 128) * sp10 / 128 + (result / 128) * sp10;
            }
        }

        progress = progress - (result / sp1c) * sp1c;
        self->field334[idx] = sp14;

        if (progress < entry->words[(unsigned char)entry->type - 1]) {
            if ((self->area.modes.flags[idx] & 0x10u) == 0) {
                goto do_finish;
            }
            if ((self->area.modes.flags[idx] & 0x20u) == 0) {
                goto do_finish;
            }
        }

        {
            int zero;
            zero = (self->field304 == 0);
            if (fn_40cb00(self, zero) != 0) {
                self->field200 = (int)self->area.words.field29c << 8;
                self->field208 = (int)self->area.words.field29e << 8;
            }
        }

        if (self->field2ec != 0) {
            unsigned char kind;
            kind = self->field305;
            if (kind == 30 || kind == 31 || kind == 26) {
                self->area.modes.flags[idx] |= 0x20u;
                self->flags248 &= 0xffffffdfu;
            }
        }

        if (self->flags248 & 1u) {
            unsigned char mode;
            mode = self->field303;
            if (mode == 1 || mode == 2) {
                if (mode == 1) {
                    fn_40cee0(self, self->field0a0, (int)g_00a37c42, 0x1333);
                } else {
                    fn_40cee0(self, self->field09c, (int)g_00a37c42, 0x1333);
                }
            }
        }

        if (self->area.modes.flags[idx] & 1u) {
            self->field32c[idx] = sp14;
        }
        self->area.modes.flags[idx] = (self->area.modes.flags[idx] & ~0x100u) | 0x10u;

        if (self->field305 == 0x1b || (self->area.modes.flags[idx] & 8u)) {
            goto stop_path;
        }
        if (self->area.modes.flags[idx] & 0x20u) {
            if (idx == 0) {
                self->field21c = 0;
                self->field218 = 0;
            }
            fn_40ddf0(self, (int)entry->words[(unsigned char)entry->type - 1] - 1, idx);
            fn_40d030(entry, (unsigned char)entry->type - 1);
            fn_40d350(self, self->field270[idx], 0x1f00, idx);
            fn_410f60(self, idx);
            return -1;
        }
        fn_410f60(self, idx);

do_finish:
        while (progress >= (int)entry->words[(unsigned char)entry->type - 1]) {
            fn_40ddf0(self, (int)entry->words[(unsigned char)entry->type - 1], idx);
            progress -= (int)entry->words[(unsigned char)entry->type - 1];
            self->area.progress[idx] = 0;
        }
        fn_40ddf0(self, progress, idx);
        goto common_finish;

stop_path:
        if (idx != 0 || self->area.words.field2a0 == 0
            || (self->flags248 & 0x20u) == 0) {
            goto full_finish;
        }
        self->area.tail.field2da -= (short)progress;
        progress = 0;

common_finish:
        fn_40d0d0(entry, progress);
        fn_40d350(self, self->field334[idx] - self->field32c[idx], 0x1f00, idx);
        return progress;

full_finish:
        fn_40ddf0(self, (int)entry->words[(unsigned char)entry->type - 1] - 1, idx);
        fn_40d030(entry, (unsigned char)entry->type - 1);
        fn_40d350(self, self->field270[idx], 0x1f00, idx);
        if (idx == 0) {
            fn_40f100(self);
            fn_410f60(self, 0);
            fn_410c40(self);
            if ((self->flags250 & 0x200u) != 0 && (self->flags250 & 0x20u) == 0) {
                fn_44d650(self);
                return -1;
            }
            goto ret_neg1;
        } else {
            if (fn_409af0(self) == 0) {
                fn_410d10(self);
            }
        }
    }

ret_neg1:
    return -1;
}
