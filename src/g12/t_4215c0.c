/*
 * probes/r_4215c0/cand.c
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004215c0 (454 B code / 464 B span), TU 12 (GAME).
 * - __fastcall(ecx=self, edx=n); returns int in eax.
 * - MSVC 5.0 SP3 CL 11.00.7022 /nologo /Gr /O2 /c under wibo 1.2.0.
 */
typedef struct S420510_Outer { unsigned char pad[0x18]; void *inner; } S420510_Outer;
typedef struct Obj { char pad[0x44]; } Obj;
typedef struct Entity {
    unsigned char pad_000[0x250];
    unsigned int flags;
    unsigned char pad_254[0x294 - 0x254];
    unsigned char state_294;
    unsigned char pad_295[0x2f2 - 0x295];
    unsigned char kind_2f2;
    unsigned char pad_2f3[0x305 - 0x2f3];
    unsigned char field_305;
    unsigned char pad_306[0x309 - 0x306];
    unsigned char field_309;
    unsigned char field_30a;
} Entity;

extern unsigned char __fastcall fn_4212c0(Entity *e);
extern int __fastcall fn_420510(S420510_Outer *p);
extern int __fastcall fn_4201e0(int n);
extern int __fastcall fn_4213d0(Entity *e);
extern int __fastcall fn_420ee0(Entity *e, int n);
extern void __fastcall fn_4206a0(Obj *p);
extern void __fastcall fn_4208d0(Entity *e);
extern void __fastcall fn_420630(Entity *e);
extern int __fastcall fn_421790(Entity *e);
extern void __fastcall fn_420cf0(Entity *e);

int __fastcall t_4215c0(Entity *self, int n)
{
    unsigned char v;
    unsigned int flags;

    v = fn_4212c0(self);
    flags = self->flags;
    if (!(flags & 0x40000)) {
        if (!(flags & 0x20000))
            return 0;
    }

    if (!(self->state_294 & 0x10)) {
        unsigned char c = self->field_305;
        if (c != 0) {
            if (c != 0x16)
                goto ret1;
        }
        if (self->field_309 != 0)
            goto ret1;
        if (self->field_30a != 0)
            return 1;
    }

    if (n < 0x190) {
        self->flags = flags & 0xfff9ffff;
        return 0;
    }

    if (flags & 0x40000) {
        if (!fn_420510((S420510_Outer *)self)) {
            if (self->kind_2f2 == 6 || self->kind_2f2 == 0x13) {
                if (fn_4201e0(0xff) < ((int)(unsigned char)fn_4212c0(self) / fn_4213d0(self))) {
                    if (fn_420ee0(self, n))
                        return 1;
                }
            }

            if (self->flags & 0x20000) {
                if (fn_4201e0(0x20) == 0) {
                    fn_4206a0((Obj *)self);
                    return 1;
                }
            }

            if (fn_4201e0(0xff) < ((int)v >> 1)) {
                fn_4208d0(self);
                return 1;
            }
            fn_420630(self);
            return 1;
        } else {
            if (fn_421790(self)) {
                fn_420cf0(self);
                return 1;
            }
            if (fn_4201e0(0xff) > ((int)v >> 1))
                fn_4208d0(self);
            else
                fn_420630(self);
            return 1;
        }
    }

    if (flags & 0x20000) {
        if (fn_4201e0(0x40) == 0) {
            fn_4206a0((Obj *)self);
            goto ret1;
        }
    }
    return 0;
ret1:
    return 1;
}
