/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00449e40..0x00449fb0 (TU 24, 359 B code / 368 B span, 29 relocs).
 * - Semantics: Loads entity 3x3 rotation + translation into GTE globals, projects origin via
 *   fn_425b80/fn_45ef80/fn_45f270, and submits depth-culled billboard via fn_4113d0.
 *   Note: PC.EXE emits duplicate translation stores (0x449eb0..0x449eee).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct Mat3x3s { short m00,m01,m02,m10,m11,m12,m20,m21,m22; } Mat3x3s;
typedef struct SVector { short vx,vy,vz,pad; } SVector;
typedef struct S { unsigned short f0; unsigned char pad2[4]; unsigned short f6; int f8; unsigned int fc; unsigned char pad10[12]; unsigned short f1c,f1e,f20; unsigned char pad22[18]; unsigned short f34; unsigned char pad36[2]; unsigned short f38,f3a,f3c,f3e; unsigned int f40; } S;
typedef struct MatPos { short mat[9]; short pad; int pos[3]; } MatPos;
typedef struct Obj4113d0 { unsigned char pad_00[0x244]; unsigned int *ot_244; } Obj4113d0;
typedef struct Entity { char pad0[0x20]; void *field_20; char pad24[0x40]; void *field_64; char pad68[0x1e8]; unsigned int field_250; } Entity;
extern Mat3x3s g_00546bd8;
extern int g_00546c38,g_00546c3c,g_00546c40;
extern SVector g_00546b60;
extern SVector g_00546b96[4];
extern short g_00546bae;
extern int g_00546bb8;
extern S g_005d9418;
extern void __fastcall fn_425b80(S *p);
extern void __fastcall fn_45ef80(S *p, SVector *out, int scale);
extern void __fastcall fn_45f270(SVector *p);
extern void __fastcall fn_4113d0(Obj4113d0 *obj, void *pos, int scale);
void __fastcall t_449e40(Entity *self)
{
    SVector box;
    void *src;
    MatPos *mp;
    int i, j;
    box.vx=0; box.vy=0; box.vz=0; box.pad=0;
    if (!(self->field_250 & 0x02000000)) return;
    if (self->field_20 == 0) return;
    if (self->field_64 != 0) src = self->field_64; else src = self->field_20;
    mp = (MatPos*)((char*)src + 0x18);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            ((short *)&g_00546bd8)[i * 3 + j] = ((short *)mp)[i * 3 + j];
        }
    }
    g_00546c38 = mp->pos[0];
    g_00546c3c = mp->pos[1];
    g_00546c40 = mp->pos[2];
    g_00546c38 = mp->pos[0];
    g_00546c3c = mp->pos[1];
    g_00546c40 = mp->pos[2];
    g_00546b60 = box;
    *(unsigned int*)&g_005d9418 = 0;
    *(unsigned int*)((char*)&g_005d9418 + 4) = 0;
    g_005d9418.f8 = 0;
    fn_425b80(&g_005d9418);
    g_00546bae = (short)g_005d9418.f8;
    fn_45ef80(&g_005d9418, g_00546b96, 0x40800000);
    g_00546bb8 = g_005d9418.f8 / 4;
    box.vx = g_00546b96[0].vx;
    box.vy = g_00546b96[0].vy;
    fn_45f270(&box);
    g_00546bb8 = (int)g_00546bae / 4;
    *(int*)&box.vz = g_00546bb8;
    {
        short ax = box.vz;
        ax = (short)(ax >> 2);
        box.vz = ax;
        if (ax >= 100) {
            fn_4113d0((Obj4113d0*)self, &box, 12);
        }
    }
    return;
}
