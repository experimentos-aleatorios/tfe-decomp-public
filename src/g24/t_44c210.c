/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044c210..0x0044c2dc (204 B code / 208 B span, TU 24, GAME).
 * - Semantics: clears bit 9 of this+0x248, calls fn_42f060, scans four slot
 *   indices, optionally calls fn_433cc0, then maybe fn_4302d0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SlotEntry {
    char pad0[0x3c];
    void *field_3c;
    char pad40[6];
    u8 field_46;
} SlotEntry;

typedef struct Obj10 {
    char pad0[0x30];
    SlotEntry *slots[14];
    char pad68[0x88];
    u16 words_f0[14];
    char pad10c[0x188];
    u32 flags_294;
    char pad298[0x5a];
    u8 type_2f2;
} Obj10;

typedef struct This44 {
    char pad0[0x10];
    Obj10 *obj10;
    char pad14[0x234];
    u32 flags_248;
} This44;

extern int __fastcall fn_42f060(This44 *self, Obj10 *obj);
extern void __fastcall fn_433cc0(Obj10 *obj, void *arg2, int arg3, int arg4);
extern void __fastcall fn_4302d0(int a1, Obj10 *obj, This44 *self, int a4, int a5, int a6, int a7);

void __fastcall t_44c210(int selfPtr, int unused)
{
    This44 *self = (This44 *)selfPtr;
    u8 arr[4] = {0x0c, 0x01, 0x02, 0x0d};
    Obj10 *obj = self->obj10;
    u32 flags = self->flags_248;

    if (obj == 0) {
        self->flags_248 = flags & ~0x200u;
        return;
    }
    if (flags & 0x200u) {
        int i;
        self->flags_248 = flags & ~0x200u;
        if (fn_42f060(self, obj) <= 0x9c40) {
            Obj10 *scan = self->obj10;
            for (i = 0; i < 4; i++) {
                u32 idx = arr[i];
                short mask = (short)(scan->words_f0[idx] & 0x1f00u);
                if (mask == 0) {
                    SlotEntry *se = scan->slots[idx];
                    if (se != 0 && se->field_3c != 0) {
                        if (scan->type_2f2 == 0x15 || scan->type_2f2 == 0x16) {
                            fn_433cc0(scan, se->field_3c, se->field_46 - 1, 1);
                        }
                        break;
                    }
                }
            }
        }
        if ((self->obj10->flags_294 & 0x20000u) == 0) {
            fn_4302d0(0, self->obj10, self, 0, 0, 0, 1);
        }
    }
}
