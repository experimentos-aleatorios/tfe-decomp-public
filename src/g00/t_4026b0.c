typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Head4026b0 {
    u8 pad0[4];
    u8 r0;          /* +0x04 */
    u8 g0;          /* +0x05 */
    u8 b0;          /* +0x06 */
    u8 code;        /* +0x07 */
    u8 pad8[4];
    u8 c0;          /* +0x0c */
    u8 d0;          /* +0x0d */
    u8 pad0e[6];
    u8 c1;          /* +0x14 */
    u8 d1;          /* +0x15 */
    u8 pad16[6];
    u8 c2;          /* +0x1c */
    u8 d2;          /* +0x1d */
    u8 pad1e[6];
    u8 c3;          /* +0x24 */
    u8 d3;          /* +0x25 */
    u8 pad26[2];
} Head4026b0;       /* sizeof == 0x28 */

typedef struct Obj4026b0 {
    Head4026b0 head; /* +0x00 .. +0x27 */
    Head4026b0 copy; /* +0x28 .. +0x4f */
    u16 out[16];     /* +0x50 */
    u16 tmp[16];     /* +0x70 */
    u16 f90;         /* +0x90 */
    u16 f92;         /* +0x92 */
    u8 f94;          /* +0x94 */
    u8 f95;          /* +0x95 */
} Obj4026b0;

extern u16 __fastcall fn_457590(int a, int b, int c, int d);
extern u16 __fastcall fn_4575d0(void *dst, int a, int b);

void __fastcall t_4026b0(Obj4026b0 *self, u16 param2, u16 param3)
{
    int i;
    u16 *base70;

    self->f94 = 1;
    self->f95 = 0;
    self->f90 = 0;
    self->f92 = fn_457590(0, 0, param2, param3);

    self->head.r0 = 0x80;
    self->head.g0 = 0x80;
    self->head.b0 = 0x80;
    self->head.code = 0x2e;
    self->head.c0 = (u8)param2;
    self->head.d0 = (u8)param3;
    self->head.c1 = (u8)param2;
    self->head.d1 = (u8)param3;
    self->head.c2 = (u8)param2;
    self->head.d2 = (u8)param3;
    self->head.c3 = (u8)param2;
    self->head.d3 = (u8)param3;

    self->copy = self->head;

    base70 = self->tmp;
    for (i = 0; i < 16; i++) {
        int val = 31 - (i * 31) / 16;
        int k;
        for (k = 0; k < 16; k++) {
            base70[k] = (u16)((((val | 0xffe0) << 5) | val) << 5 | val);
        }

        self->out[i] = fn_4575d0(base70, 0x3c0, i + 0x1f0);
    }
}
