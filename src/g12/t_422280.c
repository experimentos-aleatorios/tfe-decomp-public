/*
 * src/g12/t_422280.c -- Clean C reconstruction of 0x00422280 (569 B code / 576 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422280..0x004224C0 (TU 12, GAME).
 * - Semantics: AI combat/decision tick for an actor entity. Evaluates target
 *   engagement via fn_4212c0 / fn_4215c0, handles alert/engaged state when
 *   bit 0x0800 is already active, sets 0x0800, branches on distance param > 450,
 *   and dispatches attack / retreat / strafe actions across the 5-bit state
 *   flags (word2e8 & 0x1f) and partner flag (child->word2e8 & 0x20).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj422280 {
    unsigned char pad00[0x18];
    struct Obj422280 *child;
    unsigned char pad1c[0x24c - 0x1c];
    unsigned int flags24c;
    unsigned char pad250[0x294 - 0x250];
    unsigned char field294;
    unsigned char pad295[0x2e8 - 0x295];
    unsigned short word2e8;
    unsigned char pad2ea[0x305 - 0x2ea];
    unsigned char field305;
    unsigned char pad306[0x309 - 0x306];
    unsigned char field309;
} Obj422280;

extern int __fastcall fn_4201e0(int a);
extern int __fastcall fn_4204e0(Obj422280 *p);
extern int __fastcall fn_420510(Obj422280 *p);
extern void __fastcall fn_4206f0(Obj422280 *p);
extern void __fastcall fn_4208d0(Obj422280 *p);
extern void __fastcall fn_420cf0(Obj422280 *p);
extern void __fastcall fn_4210b0(Obj422280 *self, unsigned char flag);
extern int __fastcall fn_4212c0(Obj422280 *p);
extern int __fastcall fn_4215c0(Obj422280 *p, int param);
extern int __fastcall fn_421790(Obj422280 *p);
extern int __fastcall fn_421820(Obj422280 *p);
extern int __fastcall fn_421900(Obj422280 *self, unsigned char param);

void __fastcall t_422280(Obj422280 *self, int param)
{
    unsigned char r;
    unsigned short flags;

    r = (unsigned char)fn_4212c0(self);
    if (fn_4215c0(self, param) != 0)
        return;

    if ((self->word2e8 & 0x0800) && !(self->field294 & 0x10)) {
        if (self->field309 != 0)
            return;
        if (self->field305 == 4)
            return;
        if (self->field305 == 2)
            return;
        if (self->field305 == 3)
            return;
        if (fn_420510(self) != 0) {
            if (self->flags24c & 0x80000) {
                if (fn_421790(self) != 0) {
                    fn_420cf0(self);
                    return;
                }
            }
        }
        if (fn_421900(self, 0) != 0)
            return;
    }

    self->word2e8 |= 0x0800;

    if (param > 0x1c2) {
        if (fn_4201e0(0xff) > ((int)r >> 1)) {
            if (fn_4201e0(4) == 0) {
                fn_4210b0(self, 0);
                return;
            }
            fn_4206f0(self);
            return;
        }
        fn_4208d0(self);
        return;
    }

    flags = self->word2e8;
    if (!(flags & 0x20) && !(flags & 0x80)) {
        if (!(flags & 0x1f) && !(flags & 0x80)) {
            if (fn_4204e0(self) != 0) {
                if (fn_4201e0(2) != 0) {
                    fn_4210b0(self, 0);
                    return;
                }
                fn_4210b0(self, 1);
                return;
            }
            if (fn_421900(self, 0) != 0)
                return;
            if (fn_4201e0(0xff) < (int)r) {
                fn_4208d0(self);
                return;
            }
            fn_4210b0(self, 0);
            return;
        }
        if ((flags & 0x1f) && !(self->child->word2e8 & 0x20)) {
            if (fn_4204e0(self) != 0) {
                fn_4210b0(self, 1);
                return;
            }
            if (fn_421900(self, 0) != 0)
                return;
            if (fn_4201e0(0xff) < (int)r) {
                fn_4208d0(self);
                return;
            }
            fn_4210b0(self, 0);
            return;
        }
        if ((flags & 0x1f) && (self->child->word2e8 & 0x20)) {
            if (fn_4204e0(self) != 0) {
                fn_4210b0(self, 1);
                return;
            }
            if (fn_4201e0(0xff) >= (int)r)
                fn_4210b0(self, 0);
            else
                fn_4208d0(self);
            return;
        }
        return;
    }

    if (fn_421820(self) != 0)
        fn_4208d0(self);
    if (fn_421900(self, 0) != 0)
        return;
    fn_4210b0(self, 0);
}
