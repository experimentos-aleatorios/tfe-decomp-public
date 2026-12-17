/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004017a0..0x004018b0 (270 B code / 272 B span).
 * - __fastcall(ecx=self, edx=arg2 word, stack arg3 dword), ret $4.
 * - Inits fields, fn_457590(0,0,arg2,arg3), fills bytes, 16-iter pattern loop
 *   with fn_4575d0(f70,0x3c0,ebp+0x1f0) storing into f50[].
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern int __fastcall fn_457590(int a, int b, int c, int d);
extern int __fastcall fn_4575d0(void *buf, int arg2, int arg3);

struct Obj4017a0 {
    u8 pad00[4];
    u8 f04; u8 f05; u8 f06; u8 f07;
    u8 pad08[4];
    u8 f0c; u8 f0d;
    u8 pad0e[6];
    u8 f14; u8 f15;
    u8 pad16[6];
    u8 f1c; u8 f1d;
    u8 pad1e[6];
    u8 f24; u8 f25;
    u8 pad26[6];
    u8 f2c; u8 f2d; u8 f2e; u8 f2f;
    u8 pad30[4];
    u8 f34; u8 f35;
    u8 pad36[6];
    u8 f3c; u8 f3d;
    u8 pad3e[6];
    u8 f44; u8 f45;
    u8 pad46[6];
    u8 f4c; u8 f4d;
    u8 pad4e[2];
    u16 f50[16];
    u32 f70[8];
    u16 f90; u16 f92;
    u8 f94; u8 f95;
};

void __fastcall t_4017a0(struct Obj4017a0 *self, u16 arg2, u32 arg3)
{
    u8 b;
    u8 al;
    u32 a2;
    u32 a3;
    int i;
    u16 rv;

    b = (u8)arg3;
    a2 = (u32)(u16)arg3;
    a3 = (u32)(u16)arg2;
    i = 0;

    self->f94 = 1;
    self->f95 = 0;
    self->f90 = (u16)i;
    rv = (u16)fn_457590(0, 0, (int)a3, (int)a2);

    self->f07 = 0x2e;
    self->f92 = rv;
    al = (u8)arg2;
    self->f04 = 0x80;
    self->f2f = 0x2e;
    self->f0d = b; self->f15 = b; self->f1d = b; self->f25 = b;
    self->f35 = b; self->f3d = b; self->f45 = b; self->f4d = b;
    self->f05 = 0x80; self->f06 = 0x80;
    self->f0c = al; self->f14 = al; self->f1c = al; self->f24 = al;
    self->f2c = 0x80; self->f2d = 0x80; self->f2e = 0x80;
    self->f34 = al; self->f3c = al; self->f44 = al; self->f4c = al;

    for (i = 0; i < 16; i++) {
        int v, j;
        u16 w;
        u16 *p16 = (u16 *)self->f70;
        v = 31 - (i * 31) / 16;
        for (j = 16; j != 0; j--) {
            w = (u16)((((v | 0xffe0) << 5) | v) << 5 | v);
            *p16++ = w;
        }
        self->f50[i] = (u16)fn_4575d0(self->f70, 0x3c0, i + 0x1f0);
    }
}
