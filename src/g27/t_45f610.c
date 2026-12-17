/*
 * probes/r_45f610/READABLE.c -- Clean C reconstruction of 0x0045f610
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045f610..0x0045f6bb (TU 27, GAME, 171 B code, 176 B span)
 * - __fastcall, this in ecx, 4 stack args, ret 0x10
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Vtbl {
    void *(__fastcall *m0)(void *self);
    void *(__fastcall *m1)(void *self);
    int (__fastcall *m2)(void *self);
    void *(__fastcall *m3)(void *self);
    void *(__fastcall *m4)(void *self);
    void (__fastcall *m5)(void *self);
} Vtbl;

typedef struct Obj18 {
    Vtbl *vt;
} Obj18;

typedef struct SlotObj {
    unsigned char pad[0x18];
    Obj18 *p18;
} SlotObj;

typedef struct Rect {
    int left;
    int top;
    int right;
    int bottom;
    int size;
} Rect;

typedef struct This {
    SlotObj *slots[16];
    int field_40;
    int grid[4][4];
} This;

typedef struct Dest {
    short f00;
    unsigned char pad02[2];
    short f04;
    short f06;
    unsigned char pad08[0x0c];
    short f14;
    short f16;
    short f18;
    unsigned char pad1a[0x12];
    short f2c;
    short f2e;
    short f30;
    unsigned char pad32[6];
    short f38;
    short f3a;
    short f3c;
    short f3e;
    int f40;
} Dest;

extern void __fastcall fn_45f480(Dest *dst, void *unused_edx, Rect *src, int arg1, int index, int arg3);

void __fastcall t_45f610(This *self, void *unused_edx, Rect *rc, int a2, int a3, int a4)
{
    int i;
    int x;
    int y;
    SlotObj **p;
    SlotObj *obj;

    (void)unused_edx;

    i = 0;
    obj = self->slots[0];
    while (obj->p18->vt->m2(obj->p18) == 0) {
        obj = self->slots[++i];
    }

    ++self->field_40;

    x = rc->left >> 6;
    if (x < ((rc->right + 1) >> 6)) {
        do {
            y = rc->top >> 6;
            if (y < ((rc->bottom + 1) >> 6)) {
                int *cell = &self->grid[0][0] + (y + x * 4);
                do {
                    *cell = i;
                    y++;
                    cell++;
                } while (y < ((rc->bottom + 1) >> 6));
            }
            x++;
        } while (x < ((rc->right + 1) >> 6));
    }

    fn_45f480((Dest *)self->slots[i], rc, rc, a2, a3, a4);

    {
        SlotObj *obj2 = self->slots[i];
        void *r = obj2->p18->vt->m0(obj2->p18);
        ((Vtbl *)*(void **)r)->m5(r);
    }
}