typedef struct Prim {
    unsigned char pad0[0xf];
    unsigned char b0f;
    unsigned char b10;
    unsigned char pad2[0x1f];
    short heading;
} Prim;

typedef struct State {
    Prim *prim;
    char pad4[8];
    short s0c;
    short s0e;
    short s10;
    char pad12[22];
    int flags28;
    unsigned char flag2c;
} State;

typedef struct ShortPacket {
    short a;
    short b;
    short c;
    short d;
} ShortPacket;

extern short g_00a37d26[];
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern void __fastcall fn_41ae10(int a);
extern void * __fastcall fn_424b60(void *obj, int type, int a, int b);

void __fastcall t_40fde0(State *s, int flags)
{
    s->prim->heading = (short)-((s->prim->heading * 38) >> 7);

    if (-(((int)s->prim->heading + 0xdc) >> 5) - s->s0e <= -s->s0e)
        s->flags28 |= 0x04000000;

    if (s->flag2c & 0x4) {
        if (!(s->flags28 & 0x04000000)) {
            if (s->prim->b0f)
                fn_42e740(g_00a37d26[s->prim->b0f], 0x2666, 2, 0);
        } else {
            if (s->prim->b10)
                fn_42e740(g_00a37d26[s->prim->b10], 0x2666, 2, 0);
        }
    }

    if (flags & 0x2)
        fn_41ae10(0);

    if (flags & 0x4) {
        ShortPacket packet;
        packet.a = (short)-s->s0c;
        packet.b = s->s0e;
        packet.c = s->s10;
        packet.d = 2;
        fn_424b60(&packet, 7, 0x808080, 0);
    }
}
