typedef struct ObjSub { char pad0[0x18]; unsigned char b18; unsigned char b19; char pad1[0x24-0x1a]; short w24; short w26; } ObjSub;
typedef struct Obj { ObjSub *sub; char pad0[0x20]; int flags24; int flags28; unsigned char b2c; } Obj;
extern Obj *g_00a312e4[];
extern int g_004c6550;
extern int g_004c6554;
extern void __fastcall fn_414a30(Obj *o);
extern void __fastcall fn_415290(Obj *o, int a);
void __fastcall t_415040(Obj *o, int flag) {
    Obj *esi = o;
    if (o == 0) goto fd;
    do {
        if (flag == 0 && (esi->flags24 & 0x20000)) {
            Obj *c = g_00a312e4[esi->sub->w24];
            if (c != 0 && c != esi) { esi = c; goto process; }
        }
        if (!(esi->flags24 & 0x40000)) goto fd;
        {
            Obj *c = g_00a312e4[esi->sub->w26];
            if (c == 0 || c == esi) goto fd;
            esi = c;
        }
    process:
        if (esi->sub == 0) goto fd;
        if (esi->flags28 & 0x10000) {
            esi->b2c = (unsigned char)(esi->b2c & 0xfb);
            fn_415290(esi, 1);
            esi->sub->b19 = 0;
        } else {
            esi->b2c = (unsigned char)(esi->b2c & 0xf3);
            if (!((esi->b2c) & 0x01)) {
                esi->b2c = (unsigned char)(esi->b2c | 0x01);
                esi->flags28 = esi->flags28 | 0x200000;
                fn_414a30(esi);
            }
            esi->sub->b18 = 0;
            esi->flags24 |= 0x8000000;
        }
    } while (esi != 0);
fd:
    fn_415290(o, 1);
    o->sub->b19 = 0;
    g_004c6550 = g_004c6554;
}
