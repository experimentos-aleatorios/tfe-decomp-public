typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Vec4i { int x, y, z, w; } Vec4i;
typedef struct Rect16 { int a, b, c, d; } Rect16;
typedef struct Obj {
    u8  pad000[0x1e8]; u32 field_1e8; u8 pad1ec[0x18]; int field_204; u8 pad208[0x10];
    short field_218; short field_21a; short field_21c; u8 pad21e[4]; short field_222;
    u8 pad224[0x24]; u32 field_248; u8 pad24c[0x50]; short field_29c; short field_29e;
    u8 pad2a0[0x16]; short field_2b6; short field_2b8; short field_2ba;
    u8 pad2bc[0x30]; u8 field_2ec; u8 pad2ed[0x18]; u8 field_305;
} Obj;
extern u8 g_00a366d6;
extern void  __fastcall fn_40c380(Obj *o, u32 id, Vec4i *v);
extern void  __fastcall fn_410c20(Obj *o);
extern short __fastcall fn_41ad00(Obj *o);
extern short __fastcall fn_40d010(int x);
extern short __fastcall fn_40cff0(int x);
extern int   __fastcall fn_4412f0(Obj *o, int a29c, int a29e, Rect16 *out);
extern int   __fastcall fn_40a370(Obj *o, Vec4i *v);
extern int   __fastcall fn_44a710(Obj *o, int *p, int x29c, int x29e, int y1, int y2, int v);
int __fastcall t_41e8b0(Obj *o)
{
    Vec4i v; Rect16 out; int idx; int e; int y1, y2;
    if (o->field_2ec == 0) return 0;
    if (o->field_248 & 0x01000000u) return 0;
    fn_40c380(o, o->field_1e8, &v);
    if (o->field_305 == 0x1a) { o->field_21c = 0; o->field_218 = 0; }
    else {
        idx = (unsigned short)fn_41ad00(o);
        o->field_218 = (short)((fn_40d010(idx) * g_00a366d6 * 2) >> 6);
        o->field_21c = (short)(-(fn_40cff0(idx) * g_00a366d6 * 2) >> 6);
    }
    o->field_21a = 0; e = o->field_2ec; o->field_222 = 0;
    {
        int t;
        int b6;
        t = (int)o->field_2ba - e * e * 10000 / 7200;
        b6 = (int)o->field_2b6;
        o->field_2b8 = (short)t;
        o->field_204 = -((b6 << 4) + (v.y + ((int)(short)t << 4)));
    }
    if (fn_4412f0(o, o->field_29c, o->field_29e, &out)) {
        y1 = (unsigned int)o->field_2b8 + (int)o->field_2b6;
        y2 = ((int)o->field_21a >> 4) + y1 + 0x20;
        if (fn_44a710(o, &out, o->field_29c, o->field_29e, y1, y2, fn_40a370(o, &v))) { fn_410c20(o); return 1; }
    }
    o->field_2ec++;
    return 0;
}
