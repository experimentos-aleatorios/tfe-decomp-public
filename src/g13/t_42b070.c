/*
PORT NOTES:
Target: PC.EXE VA 0x0042b070; __fastcall TSpark update/spawn helper.
MSVC 5.0 SP3 /nologo /Gr /O2 /c. Frame 0x3c, ebx/ebp/esi/edi.
*/
#include <stdlib.h>
typedef struct Vec3s { short x; short y; short z; } Vec3s;
typedef struct SearchParams { int f0; Vec3s v; short pad0e; int f10; int pad14; int f18; } SearchParams;
typedef struct Ctx { char pad00[0x30]; void *arr30[1]; char pad34[0x204-0x34]; int field204; char pad208[0x250-0x208]; unsigned int field250; char pad254[0x2f3-0x254]; unsigned char field2f3; } Ctx;
typedef struct TSpark { short alive; char pad02[2]; short field04; short field06; Ctx *ctx; char pad0c[0x14-0x0c]; short x; short y; short z; short link; char pad1c[0x2a-0x1c]; short field2a; char pad2c[0x40-0x2c]; int timer; } TSpark;
extern void __fastcall fn_40c460(void *obj, Vec3s *out);
extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern short __fastcall fn_41ad00(Ctx *ctx);
extern void *__fastcall fn_424b60(void *obj, int type, int a, int b);
extern Ctx *__fastcall fn_42f250(Vec3s *dst, Ctx *ctx, int *p34, int arg1c, int magic);
extern int __fastcall fn_441530(int n);
extern int g_00a2d880,g_00a2d884,g_00a2d888,g_00a2d890,g_00a2d894,g_00a2d898;
extern short g_00a2d8a0,g_00a2d8a4,g_00a2d8a8;

void __fastcall t_42b070(TSpark *s)
{
    int sl10, sl14;
    int flag;
    int sl1c;
    int distp;
    Vec3s v2c, v24;
    SearchParams sp;
    Ctx *ctx;
    Ctx *found;
    int dx, dy, dz;

    ctx = s->ctx;
    flag = 0;
    fn_40c460(ctx->arr30[s->field04], &v2c);
    fn_40c460(ctx->arr30[s->field06], &v24);
    dx = (int)v24.x - (int)v2c.x; dy = (int)v24.y - (int)v2c.y; dz = (int)v24.z - (int)v2c.z;
    sp.f0 = 4; sp.f10 = 0x32; distp = dx*dx + dy*dy + dz*dz; sp.f18 = 0;
    sl1c = (int)fn_41ad00(ctx);
    found = fn_42f250(&v24, ctx, &sp.f0, sl1c, 0x2aaa);
    if (found) {
        flag = 1;
        do {
            int packed = ((found->field2f3 << 8) | ctx->field2f3) << 8 | s->field04;
            if (fn_424b60(0,0x2d,0xb0100,(int)packed)) {
                sl10 = 0;
                do {
                    sl14 = 4;
                    { int idx = sl10; do {
                        int p2 = ((found->field2f3 << 8) | ctx->field2f3) << 8 | s->field04;
                        fn_424b60(0,0x2d,idx,(int)p2); idx += 2; sl14--;
                    } while (sl14); }
                    sl10++;
                } while (sl10 < 7);
                found->field250 |= 0x01000000;
            }
            found = fn_42f250(&v24, ctx, &sp.f0, sl1c, 0x2aaa);
        } while (found);
    }
    if (flag) return;
    sp.f0 = 0xb; sp.f18 = 0;
    { Ctx *e = fn_42f250(&v24, ctx, &sp.f0, sl1c, 0x2aaa);
      if (e) { int diff = abs(e->field204 - ctx->field204); if (diff <= 0xc80) { v24.x = sp.v.x; v24.y = sp.v.y; v24.z = sp.v.z; goto after_pick; } } }
      { int ang = (0x4000 - (int)fn_41ad00(s->ctx)) & 0xffff; int sval; int cval;
      g_00a2d890=(int)v24.x; g_00a2d894=(int)v24.y; g_00a2d884=(int)v24.y; g_00a2d898=(int)v24.z;
      sval=(int)fn_40cff0(ang); sval=sval+sval*2; sval=sval+sval*4;
      v24.x-=(short)(((sval+sval*4)<<4)>>14);
      cval=(int)fn_40d010(ang); cval=cval+cval*2; cval=cval+cval*4;
      v24.z+=(short)(((cval+cval*4)<<4)>>14);
      g_00a2d880=(int)v24.x;
      g_00a2d888=(int)v24.z;
      if (fn_441530(3)) { v24.x=g_00a2d8a0; v24.y=g_00a2d8a4; v24.z=g_00a2d8a8; } }
after_pick:
    if (s->timer) { dx=(int)s->x-(int)v24.x; dy=(int)s->y-(int)v24.y; dz=(int)s->z-(int)v24.z; if (dx*dx+dy*dy+dz*dz < 0x15f90) return; }
    { int d; dx=(int)v24.x-(int)v2c.x; dy=(int)v24.y-(int)v2c.y; dz=(int)v24.z-(int)v2c.z; d=dx*dx+dy*dy+dz*dz;
      if (d <= distp) { s->x=v2c.x; s->y=v2c.y; s->z=v2c.z; } else { s->x=v24.x; s->y=v24.y; s->z=v24.z; } }
    s->timer++; s->link = s->field2a;
    { int packed = (ctx->field2f3 << 8) | s->field04;
      if (fn_424b60(&s->x, 0x2d, 0xb0100, (int)packed)) {
        sl10=0; do { int idx=sl10; sl14=4; do { int p2=(ctx->field2f3<<8)|s->field04;
          fn_424b60(&s->x,0x2d,idx,p2); idx+=2; sl14--; } while(sl14); sl10++; } while(sl10<7);
      } }
}
