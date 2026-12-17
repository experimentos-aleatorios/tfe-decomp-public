/* PORT NOTES:
 * Target: PC.EXE VA 0x00434930..0x00434a60 (TU 17, GAME, 299 B code / 304 B span).
 * Semantics: __fastcall method on Obj. The byte at +0x2F4 indexes g_00a6905a[];
 * a non-zero entry is copied/type-checked into +0x2F9/+0x309/+0x30A/+0x30B.
 * Otherwise the index is range-gated and checked by three callbacks, then flags
 * in *g_004b5c58 gate decrement of a counter word selected by +0x2F9 or +0x2F4.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <stddef.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Obj434930 {
    u8 pad0[0x2F4];
    u8 byte2F4;
    u8 pad2F5[0x2F9 - 0x2F5];
    u8 byte2F9;
    u8 pad2FA[0x305 - 0x2FA];
    u8 byte305;
    u8 pad306[0x309 - 0x306];
    u8 byte309;
    u8 byte30A;
    u8 byte30B;
} Obj434930;

typedef struct G4b5c58 {
    u32 flags;
    u8 pad4[0x14];
    u16 words[1];
} G4b5c58;

extern u16 g_00a6905a[];
extern G4b5c58 *g_004b5c58;
extern short g_004c6558;

extern int __fastcall fn_42b9c0(Obj434930 *obj);
extern int __fastcall fn_42ba50(Obj434930 *obj);
extern int __fastcall fn_42b950(Obj434930 *obj);

void __fastcall t_434930(Obj434930 *obj)
{
    u16 *entry = &g_00a6905a[obj->byte2F4];

    if (*entry == 0) {
        if (obj->byte2F4 >= 2 && obj->byte2F4 < 0x15)
            return;
        if (obj->byte2F4 >= 0x1C)
            return;
        if (obj->byte2F4 == 0x1A) {
            if (!fn_42b9c0(obj))
                return;
        }
        if (obj->byte2F4 == 0x19) {
            if (!fn_42ba50(obj))
                return;
        }
        if (obj->byte2F4 == 0x1B) {
            if (!fn_42b950(obj))
                return;
        }

        {
            G4b5c58 *g = g_004b5c58;
            u32 flags = g->flags;

            if (flags & 0x1000000)
                return;
            if (flags & 8)
                return;

            if (obj->byte2F9 == 2 || obj->byte2F9 == 3 || obj->byte2F9 == 4 || obj->byte2F9 == 5 ||
                obj->byte2F9 == 0xC || obj->byte2F9 == 0xD || obj->byte2F9 == 0xE || obj->byte2F9 == 0xF) {
                if (g_004c6558 != 0xF)
                    return;
                g->words[obj->byte2F9]--;
            } else {
                g->words[obj->byte2F4]--;
            }
        }
    } else {
        obj->byte2F9 = obj->byte2F4;
        if (obj->byte305 == 0) {
            obj->byte309 = *(u8 *)entry;
            return;
        }
        if (obj->byte30A != *entry + 1) {
            obj->byte30B = 0x7F;
            obj->byte30A = (u8)(*entry + 1);
        }
        return;
    }
}
