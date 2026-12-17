/*
 * PORT NOTES for 0x00433cc0 (TU 16, 575 B code / 576 B span)
 *
 * Clean C decompilation of PC.EXE VA 0x00433cc0..0x00433eff.
 *
 * Verified byte-identical (CL.EXE 11.00.7022 /nologo /Gr /O2 /c, differing=0, CLEAN).
 */

typedef struct Flags {
    unsigned int reserved0 : 6;
    unsigned int pending : 1;
    unsigned int done : 1;
    unsigned int reserved1 : 24;
} Flags;

typedef struct Node {
    unsigned char pad0[0x18];
    struct Node *next;
    unsigned char pad1[0x30 - 0x1c];
    struct Node *arr_30[48];
    short arr_f0[0x110 / 2];
    int x;
    int pad_204;
    int y;
    unsigned char pad2[0x248 - 0x20c];
    unsigned int flags_248;
    unsigned int flags_24c;
    unsigned int flags;
    unsigned char pad3[0x294 - 0x254];
    unsigned int field_294;
    unsigned char pad4[0x2e8 - 0x298];
    unsigned short field_2e8;
    unsigned char pad5[0x305 - 0x2ea];
    unsigned char field_305;
    unsigned char pad6[0x309 - 0x306];
    unsigned char field_309;
} Node;

typedef struct S3c {
    struct S3c *parent;
    unsigned char pad0[0x3c - 4];
    void *field_3c;
} S3c;

typedef struct S_esi {
    union {
        unsigned char b0;
        struct {
            unsigned char bf0 : 4;
            unsigned char bf1 : 4;
        };
    };
    unsigned char b1;
    unsigned short pad2;
    short s4;
    short s6;
    short s8;
    short pad_a;
    int i0c;
    int i10;
    int i14;
    int pad_18;
    short s1c;
    short s1e;
    short s20;
} S_esi;

typedef struct Vec3s {
    short x;
    short y;
    short z;
} Vec3s;

extern Node *g_004c6560;
extern short g_00a37c70;

extern void __fastcall fn_40c460(Node *n, Vec3s *out);
extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern int __fastcall fn_418d80(void);
extern int __fastcall fn_41ad00(Node *n);
extern int __fastcall fn_41ae90(int dx, int dy);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern void __fastcall fn_4338e0(Flags *f, Node *n, int on, int clr, int test);
extern S3c *__fastcall fn_433bf0(Node *this);
extern S_esi *__fastcall fn_433c50(void *self, int flag, int *outMask);

void *__fastcall t_433cc0(Node *self, void *a2, int arg3, int arg4)
{
    Node *player = g_004c6560;
    void *ret = 0;
    int idx;
    Node *sub;
    S_esi *esi;
    S3c *s3c;
    int angle;
    Vec3s vec;

    if (self->flags_24c & 0x21000000)
        return 0;

    if (arg3 == 0 || arg3 == 12 || arg3 == 11 || arg3 == 13 || arg3 == 14 || arg3 == 15 ||
        arg3 == 22 || arg3 == 24 || arg3 == 26 || arg3 == 28 || arg3 == 30)
        return 0;

    if (self->arr_f0[arg3] & 0x1f00)
        return 0;

    sub = self->arr_30[arg3];
    if (sub) {
        idx = arg3;
        esi = fn_433c50(self, 0, &arg3);
        if (esi) {
            s3c = fn_433bf0(sub);
            fn_4338e0((Flags *)self, sub, arg3, 0x1f00, arg3 ^ 0x1f00);
            ret = a2;
            if (s3c->field_3c) {
                ret = s3c->field_3c;
            } else if (s3c->parent && s3c->parent->field_3c) {
                ret = s3c->parent->field_3c;
            }
            if (arg4) {
                fn_42e740(g_00a37c70, 0x2666, 0, (int)self);
            }
            fn_40c460(sub, &vec);
            angle = fn_41ae90((player->x - self->x) >> 8, (player->y - self->y) >> 8);
            {
                int t;
                int rem = fn_418d80() % 0x1c71;
                {
                    unsigned char v = esi->b0 & 0xF0;
                    do { t = angle << 4; } while (0);
                    esi->b0 = v;
                }
                esi->b1 = (unsigned char)(idx + 1);
                esi->s4 = 0x4000;
                esi->s6 = 0x4000;
                angle = rem + t - 0x8e38;
            }
            esi->s8 = (short)(-0x8000 - fn_41ad00(self));
            esi->i0c = -(int)vec.x << 8;
            esi->i10 = (int)vec.y << 8;
            esi->i14 = (int)vec.z << 8;
            esi->s1c = (short)(-((fn_40d010(angle) * 15) >> 6));
            esi->s1e = 0x2000;
            esi->s20 = (short)(-((fn_40cff0(angle) * 15) >> 6));
            esi->b0 = 0x10;
            self->flags_248 |= 0x4000000;
        }
    }
    return ret;
}
