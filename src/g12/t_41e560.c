/*
 * probes/r_41e560/cand.c -- candidate for PC.EXE 0x0041e560
 */

typedef struct Obj41E560 {
    char pad0[0x248];
    unsigned char flags248;
    char pad249[0x2b6 - 0x249];
    short field2B6;
    char pad2B8[0x2bc - 0x2b8];
    unsigned short field2BC;
    char pad2BE[0x2c0 - 0x2be];
    short field2C0;
} Obj41E560;

typedef struct Arg2_41E560 {
    unsigned int flags;
    short pad4;
    short field6;
} Arg2_41E560;

typedef struct Ret445950 {
    char pad0[0x64];
    short field64;
} Ret445950;

typedef struct Table41E560 {
    unsigned short lowBits : 10;
    short setFlag : 1;
    unsigned short highBits : 5;
    unsigned short pad2[0x3d];
} Table41E560;

extern Table41E560 g_00a2fc56[0x20];
extern unsigned short g_00a5c7b4;
extern unsigned int g_00a5c7b0;
extern unsigned int g_004c6538;

extern Ret445950 *__fastcall fn_445950(unsigned short id);

void __fastcall t_41e560(Obj41E560 *self, Arg2_41E560 *a2)
{
    if (self->field2C0 <= 0x32) {
        if (a2->flags & 0x2000) {
            int v = self->field2B6;
            int a = a2->field6;
            int hi = v + 0xc8;
            if (v <= a && hi >= a) {
                self->field2C0 = 0x31;
            } else {
                self->field2C0 = 0x32;
            }
        }
    }

    if (a2->flags & 0x2000) {
        Ret445950 *r = fn_445950(self->field2BC);
        if (r != 0 && r->field64 > 0 && (self->flags248 & 0x10)) {
            Table41E560 *p = g_00a2fc56;
            int i = 0x20;
            do {
                p->setFlag = 1;
                p++;
            } while (--i);
            if (!(g_00a5c7b4 & 0x20)) {
                g_00a5c7b4 |= 0x820;
                g_00a5c7b0 = g_004c6538;
            }
        } else {
            Table41E560 *p = g_00a2fc56;
            int i = 0x20;
            do {
                p->setFlag = 0;
                p++;
            } while (--i);
        }
    }
}
