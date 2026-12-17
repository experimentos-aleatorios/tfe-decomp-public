/*
 * probes/r_45f720/READABLE.c -- Clean C reconstruction of PC.EXE 0x0045f720
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045f720 (TU 27, 87 B code / 96 B span).
 * - Semantics: Walks the 4x4 grid of zone indices held at self+0x44. For each
 *   cell holding an index other than -1, the indexed entry of the pointer
 *   table at self+0 is fetched; a non-NULL entry exposes an object at
 *   entry+0x18 whose virtual slot +0x1c is invoked, while a NULL entry
 *   reports "Attention : zone nulle" through fn_45b2b0(0, msg). Every
 *   processed cell is reset to -1 and self->state (self+0x40) is finally
 *   cleared to 0.
 * - Inputs/outputs: `self` is a ZoneMgr*; the function only mutates the
 *   manager (grid cells cleared to -1, state cleared to 0) and may call the
 *   virtual method at vtable+0x1c on each visited zone object.
 * - Globals: string literal at 0x004b6c2c referenced as g_004b6c2c (keeps
 *   .data byte-identical); logging helper fn_45b2b0 at 0x0045b2b0.
 * - Structs: ZoneMgr (+0x00 slots[16], +0x40 state, +0x44 grid[16]),
 *   ZoneSlot (+0x18 obj), ZoneObj (+0x00 vtbl), ZoneObjVtbl (+0x1c slot1c).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct ZoneObjVtbl {
    void (*pad[7])(void);
    void (__fastcall *slot1c)(void *self);
} ZoneObjVtbl;

typedef struct ZoneObj {
    ZoneObjVtbl *vtbl;
} ZoneObj;

typedef struct ZoneSlot {
    char pad[0x18];
    ZoneObj *obj;
} ZoneSlot;

typedef struct ZoneMgr {
    ZoneSlot *slots[16]; /* +0x00 */
    int state;           /* +0x40 */
    int grid[16];        /* +0x44 */
} ZoneMgr;

extern void __cdecl fn_45b2b0(int code, const char *msg);
extern const char g_004b6c2c[];

void __fastcall t_45f720(ZoneMgr *self)
{
    int row;
    int col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            int *cell = &self->grid[row * 4 + col];
            int index = *cell;
            if (index != -1) {
                ZoneSlot *slot = self->slots[index];
                if (slot) {
                    ZoneObj *obj = slot->obj;
                    obj->vtbl->slot1c(obj);
                } else {
                    fn_45b2b0(0, g_004b6c2c);
                }
                *cell = -1;
            }
        }
    }
    self->state = 0;
}
