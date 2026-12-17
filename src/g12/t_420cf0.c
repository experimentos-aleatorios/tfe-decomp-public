/*
 * probes/r_420cf0/cand.c -- reconstruction of 0x00420cf0
 */
typedef struct Obj Obj;
struct Obj {
    unsigned char pad00[0x18];
    Obj *link;
    unsigned char pad1c[0x30 - 0x1c];
    void *model30;
    unsigned char pad34[0x58 - 0x34];
    void *model58;
    unsigned char pad5c[0x60 - 0x5c];
    void *model60;
    void *model64;
    unsigned char pad68[0x24c - 0x68];
    unsigned int field24c;
    unsigned char pad250[0x294 - 0x250];
    unsigned int field294;
    unsigned char pad298[0x2e8 - 0x298];
    unsigned short flags2e8;
    unsigned char pad2ea[0x305 - 0x2ea];
    unsigned char state305;
    unsigned char field306;
    unsigned char field307;
    unsigned char field308;
    unsigned char field309;
    unsigned char field30a;
};
typedef struct SVECTOR { short x; short y; short z; short pad; } SVECTOR;
extern int g_00a2d880, g_00a2d884, g_00a2d888, g_00a2d890, g_00a2d894, g_00a2d898;
extern void __fastcall fn_40c460(void *mtx, SVECTOR *out);
extern short __fastcall fn_40cff0(int angle);
extern short __fastcall fn_40d010(int angle);
extern short __fastcall fn_41ad00(Obj *o);
extern int __fastcall fn_4201e0(int a);
extern int __fastcall fn_441530(int a);

void __fastcall t_420cf0(Obj *o)
{
    SVECTOR ownPos;
    SVECTOR linkPos;
    unsigned int f294;
    unsigned char b;
    int ang;
    int v;
    int c;

    f294 = o->field294;
    f294 &= ~0x18u;
    o->field30a = 0;
    o->field309 = 0;
    o->field308 = 0x7f;
    o->field294 = f294;
    o->flags2e8 &= 0xff40u;
    o->link->flags2e8 &= ~0x20u;
    b = o->field24c;
    if (!(b & 0xc0)) {
        void *m; Obj *lnk;
        m = o->model58;
        if (m) fn_40c460(m, &ownPos);
        else { m = o->model64; if (m) fn_40c460(m, &ownPos); else fn_40c460(o->model30, &ownPos); }
        lnk = o->link;
        m = lnk->model60;
        if (m) fn_40c460(m, &linkPos);
        else { m = lnk->model64; if (m) fn_40c460(m, &linkPos); else fn_40c460(lnk->model30, &linkPos); }

        g_00a2d884 = linkPos.y;
        g_00a2d880 = linkPos.x;
        g_00a2d888 = linkPos.z;

        ang = (int)fn_41ad00(o) - 0x4000;
        g_00a2d890 = (int)ownPos.x + (((int)fn_40d010(ang) * 200) >> 14);
        c = (int)fn_40cff0(ang);
        c = c * 200;
        g_00a2d898 = (int)ownPos.z + (c >> 14);
        g_00a2d894 = (int)ownPos.y;
        if (fn_441530(4)) { o->state305 = 3; return; }

        ang = (int)fn_41ad00(o) + 0x4000;
        g_00a2d890 = (int)ownPos.x + (((int)fn_40d010(ang) * 200) >> 14);
        c = (int)fn_40cff0(ang);
        g_00a2d898 = (int)ownPos.z + ((c * 200) >> 14);
        g_00a2d894 = (int)ownPos.y;
        if (fn_441530(4)) { o->state305 = 2; return; }
    }

    if (o->field24c & 0x40) { o->state305 = 2; return; }
    if (o->field24c & 0x80) { o->state305 = 3; return; }
    if (fn_4201e0(2)) { o->state305 = 2; return; }
    o->state305 = 3;
}
