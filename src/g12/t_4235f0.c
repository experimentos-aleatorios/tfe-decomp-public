/* PORT NOTES
 * Reconstructed from PC.EXE 0x004235f0 (TU 12).
 * __fastcall spawner: derives an angle from arg4 plus a random phase,
 * fills the caller sprite, then spawns two children with slightly
 * different scale factors and copies the shared state into them.
 */

typedef struct Obj10 { char pad0[4]; void *field4; } Obj10;
typedef struct Src { short f0; short f2; short f4; short f6; } Src;

typedef struct B {
    short f00;
    short pad02;
    short f04;
    short f06;
    void *f08;
    unsigned char pad0c[4];
    int f10;
    short f14;
    short f16;
    short f18;
    unsigned char pad1a[0x0a];
    short f24;
    short f26;
    short f28;
    unsigned char pad2a[2];
    short f2c;
    short f2e;
    short f30;
    unsigned char pad32[4];
    short f36;
    short f38;
    short f3a;
    short f3c;
    short f3e;
    int f40;
    int f44;
} B;

extern Obj10 *g_00a319a4;
extern Obj10 *g_00a319a8;
extern Obj10 *g_00a319ac;

extern int __fastcall fn_418dd0(void);
extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern B *__fastcall fn_424ad0(void);
extern short __fastcall fn_44f5c0(Obj10 *obj);

void __fastcall t_4235f0(Src *src, B *dst, int a3, int a4)
{
    B *p;
    int m;

    if (!g_00a319a4 || !g_00a319a8 || !g_00a319ac)
        return;

    a4 += ((fn_418dd0() & 0x1f) - 0x0f) << 16;
    m = (fn_418dd0() & 7) + 0x10;

    dst->f00 = 7;
    dst->f10 = (int)g_00a319a4;
    dst->f36 = fn_44f5c0(((Obj10 *)dst->f10)->field4);
    dst->f44 = a3;
    dst->f14 = src->f0;
    dst->f16 = src->f2;
    dst->f18 = src->f4;
    dst->f2c = dst->f2e = dst->f30 = (src->f6 + 2) << 8;
    dst->f24 = (short)((fn_40cff0(a4) * m) >> 14);
    dst->f28 = (short)((fn_40d010(a4) * m) >> 14);
    dst->f26 = 0;
    dst->f04 = 0;
    dst->f40 = 0;
    dst->f38 = 0;

    p = fn_424ad0();
    if (p) {
        p->f00 = 7;
        p->f10 = (int)g_00a319a8;
        p->f36 = fn_44f5c0(((Obj10 *)p->f10)->field4);
        p->f44 = dst->f44;
        p->f14 = dst->f14;
        p->f16 = dst->f16;
        p->f18 = dst->f18;
        p->f2c = p->f2e = p->f30 = (src->f6 + 1) << 8;
        p->f24 = (short)((fn_40cff0(a4) * (m + 8)) >> 14);
        p->f28 = (short)((fn_40d010(a4) * (m + 8)) >> 14);
        p->f26 = 0;
        p->f04 = 0;
        p->f40 = 0;
        p->f38 = 0;
    }

    p = fn_424ad0();
    if (p) {
        p->f00 = 7;
        p->f10 = (int)g_00a319ac;
        p->f36 = fn_44f5c0(((Obj10 *)p->f10)->field4);
        p->f44 = dst->f44;
        p->f14 = dst->f14;
        p->f16 = dst->f16;
        p->f18 = dst->f18;
        p->f2c = p->f2e = p->f30 = src->f6 << 8;
        p->f24 = (short)((fn_40cff0(a4) * (m + 16)) >> 14);
        p->f28 = (short)((fn_40d010(a4) * (m + 16)) >> 14);
        p->f26 = 0;
        p->f04 = 0;
        p->f40 = 0;
        p->f38 = 0;
    }
}
