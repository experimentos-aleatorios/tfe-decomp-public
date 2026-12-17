/*
 * src/game/t_494180.c -- Clean C reconstruction of 0x00494180 (173 B code / 176 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00494180..0x0049412f (TU 100), a game object method.
 * - Semantics: Performs end-of-frame/state teardown on a game object: optional
 *   cleanup subroutines, dispatch to one of two completion paths, computes a
 *   boolean for a state-call, then two final vtable-style callbacks.
 * - Inputs: `self` in ECX (__fastcall); no returned value.
 * - Structs: Tag (the object, fields at 0x00/0x04/0xa0/0xa8/0xac/0xb0/0xdc/0x154),
 *   A (callback + flag at 0x14), B (callback at 0x18), D (callback at 0x04).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Tag Tag;
typedef void (__fastcall *Callback)(Tag *self);

typedef struct {
    Callback cb;      /* 0x00 */
    char pad[0x10];   /* 0x04 */
    int flag;         /* 0x14 */
} A;

typedef struct {
    char pad[0x18];   /* 0x00 */
    Callback func;    /* 0x18 */
} B;

typedef struct {
    char pad[0x04];   /* 0x00 */
    Callback func;    /* 0x04 */
} D;

struct Tag {
    A *a;             /* 0x00 */
    B *b;             /* 0x04 */
    char pad0[0x98];  /* 0x08 */
    int count;        /* 0xa0 */
    char pad1[0x04];  /* 0xa4 */
    void *p_a8;       /* 0xa8 */
    int flag_ac;      /* 0xac */
    void *p_b0;       /* 0xb0 */
    char pad2[0x28];  /* 0xb4 */
    void *p_dc;       /* 0xdc */
    char pad3[0x74];  /* 0xe0 */
    D *d;             /* 0x154 */
};

extern void __fastcall fn_49a8c0(Tag *self, int arg);
extern void __fastcall fn_49a1a0(Tag *self);
extern void __fastcall fn_499770(Tag *self);
extern void __fastcall fn_4991c0(Tag *self, int arg);
extern void __fastcall fn_498c20(Tag *self);
extern void __fastcall fn_4980c0(Tag *self);
extern void __fastcall fn_497780(Tag *self);
extern void __fastcall fn_496be0(Tag *self, int arg);
extern void __fastcall fn_496a40(Tag *self, int arg);
extern void __fastcall fn_493950(Tag *self);

void __fastcall t_494180(Tag *self)
{
    fn_49a8c0(self, 0);
    if (self->p_a8 == 0) {
        fn_49a1a0(self);
        fn_499770(self);
        fn_4991c0(self, 0);
    }
    fn_498c20(self);
    if (self->flag_ac) {
        self->a->flag = 1;
        self->a->cb(self);
    } else if (self->p_dc) {
        fn_4980c0(self);
    } else {
        fn_497780(self);
    }
    fn_496be0(self, self->count > 1 || self->p_b0 != 0);
    fn_496a40(self, 0);
    fn_493950(self);
    self->b->func(self);
    self->d->func(self);
}
