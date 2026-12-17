/*
 * PORT NOTES:
 * Probe for 0x00483550 (TU 83, 165 B code / 176 B span).
 * __fastcall method: ecx = Obj483550 *obj.
 * Decodes two obfuscated Vec4f pointers (XOR 0xA5A5A5A5), stores a
 * callback at g_007bce50, then if fn_47b3b0 accepts the pair it
 * snapshots four floats, calls fn_4819d0, converts floats via __ftol
 * chain, and forwards to fn_45dff0.
 */

typedef struct Vec4f {
    float x;
    float y;
    float z;
    float w;
} Vec4f;

typedef struct Obj483550 {
    unsigned char pad0[4];
    unsigned char f4;
    unsigned char f5;
    unsigned char f6;
    unsigned char pad7[1];
    Vec4f *f8;
    Vec4f *fc;
} Obj483550;

typedef struct Obj45dff0 {
    char pad[0x1c];
    int field_1c;
} Obj45dff0;

extern int g_004b5c70;
extern int g_004b5c74;
extern void (__cdecl *g_007bce50)(void *);
extern Obj45dff0 *g_007a09bc;

extern void __cdecl fn_47b010(void *);
extern int __fastcall fn_47b3b0(int a, int b, Vec4f *p8, Vec4f *pc);
extern int __fastcall fn_4819d0(unsigned char a, unsigned char b, unsigned char c);
extern void __fastcall fn_45dff0(Obj45dff0 *obj, int edx, int a, int b, int c, int d);

int __fastcall t_483550(Obj483550 *obj)
{
    Vec4f *p8;
    Vec4f *pc;
    float v[4];
    int c70;
    int c74;

    c74 = g_004b5c74;
    c70 = g_004b5c70;

    p8 = (Vec4f *)((unsigned int)obj->f8 ^ 0xA5A5A5A5u);
    pc = (Vec4f *)((unsigned int)obj->fc ^ 0xA5A5A5A5u);

    g_007bce50 = fn_47b010;

    if (fn_47b3b0(c70, c74, p8, pc))
    {
        int r;

        v[0] = pc->y;
        v[1] = pc->x;
        v[2] = p8->y;
        v[3] = p8->x;

        r = fn_4819d0(obj->f4, obj->f5, obj->f6);
        fn_45dff0(g_007a09bc, (int)v[3], (int)v[2], (int)v[1], (int)v[0], r);
    }

    return 1;
}
