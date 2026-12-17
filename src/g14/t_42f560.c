/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042f560..0x0042f720 (TU 14, 434 B code / 448 B span).
 * - Semantics: Handles actor damage/state trigger, level-9 actor list cleanup across
 *   g_00a312e4[432], and spawns death/reaction state via fn_42f720/fn_42f760.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct Chunk Chunk;
typedef struct Actor Actor;

struct SubData { unsigned char pad0[0x1c]; short f1c; };
struct Chunk { Actor *f0; Actor *f4; struct SubData *f8; unsigned char pad0c[0x18-0x0c]; unsigned char b18; };
struct Actor { Chunk *f0; unsigned char pad04[0x20]; unsigned int f24; unsigned int f28; unsigned char f2c; unsigned char pad2d[0x30-0x2d]; unsigned char f30; };

typedef struct Item_414980 { unsigned char _p0[0x0c]; short x,y,z; unsigned char _p1[0x20-0x12]; int f20,f24; unsigned char _p2[0x2c-0x28]; unsigned char f2c; } Item_414980;

typedef struct Self { unsigned char pad0[0x248]; unsigned int flags; unsigned int f24c; unsigned int f250; unsigned char pad254[0x2c2-0x254]; unsigned short w2c2; unsigned char pad2c4[0x2f2-0x2c4]; unsigned char b2f2; unsigned char pad2f3[0x304-0x2f3]; unsigned char b304; unsigned char b305; unsigned char b306; } Self;

extern short g_004c6558;
extern unsigned int g_004c64b8;
extern int g_00a366c4;
extern int g_00a366b0;
extern Actor *g_00a312e4[432];

extern Item_414980 * __fastcall fn_414980(unsigned short key);
extern void __fastcall fn_414b50(Actor *a, Actor *b);
extern void __fastcall fn_42b890(Self *self);
extern void __fastcall fn_42f720(Self *o, unsigned int x);
extern void __fastcall fn_42f760(Self *o, unsigned int x);
extern void * __fastcall fn_424b60(Self *self, int type, int a, int b);

void __fastcall t_42f560(Self *self, int v, unsigned int mask)
{
    if (self->flags & 0x12080000)
        return;
    if ((int)(unsigned char)self->b304 == v)
        return;
    if ((int)(unsigned char)self->b305 == v) {
        if ((int)(unsigned char)self->b306 == v)
            return;
    }

    if (g_004c6558 == 4 && self->b2f2 == 0 && g_00a366c4 != 0)
        g_00a366b0 = 0x10;

    self->flags |= mask;
    self->w2c2 = 0;

    if (g_004c6558 == 9) {
        Actor **pp;
        g_004c64b8 = 0;
        {
            Item_414980 *item = fn_414980(0x49);
            unsigned char fc = item->f2c;
            fc &= 0xfb;
            item->f2c = fc;
        }

        for (pp = g_00a312e4; (int)pp < (int)(g_00a312e4 + 432); pp++) {
            Actor *a = *pp;
            if (a == 0)
                continue;
            if (a->f0 == 0)
                continue;
            if (a->f2c & 0x08) {
                if (a->f0->f4 != 0 && a->f0->f4->f30 == 0x7f)
                    fn_414b50(a, a->f0->f4);
            }
            if (a->f30 == 0x7f) {
                a->f2c &= ~(0x01 | 0x04 | 0x08);
                a->f24 |= 0x08000000;
                a->f0->b18 = 0;
            }
            if (a->f2c & 0x04) {
                if (a->f0->f0 != 0 && a->f0->f0->f30 == 0x85)
                    fn_414b50(a, a->f0->f0);
            }
            if (a->f30 == 0x85) {
                a->f2c = (a->f2c & ~(0x04 | 0x08)) | 0x01;
                a->f28 &= ~0x01000000;
                if (a->f0->f8 != 0)
                    a->f0->f8->f1c = 0;
            }
        }
    }

    if (self->b2f2 == 0x0e || self->b2f2 == 0x07 || self->b2f2 == 0x08) {
        if (!(self->f250 & 0x8000) && !(self->f24c & 0x20000000)) {
            fn_42f720(self, 0);
            fn_424b60(self, 0x27, 0, 0);
            return;
        }
    }

    fn_42f760(self, (unsigned int)v);
    fn_42b890(self);
}
