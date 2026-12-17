/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00449580 (TU 24, GAME). __fastcall, ecx=obj.
 * Pulses packed RGB at +0x254, toggled by +0x2F6. Advances phase +0x320,
 * two fn_40cff0 calls for vertical/angle, copies angles to +0x20, overwrites
 * pitch from g_00a5c66a. MSVC 5.0 SP3 /nologo /Gr /O2 /c.
 */
typedef struct Obj20 { char pad[0x40]; short f40; short f42; short f44; } Obj20;
typedef struct Obj {
    char pad0[0x20]; Obj20 *p20; char pad24[0x1E0];
    int f204; char pad208[0x8];
    short f210; short f212; short f214; char pad216[0x3E];
    int f254; char pad258[0x9E];
    unsigned char f2f6; char pad2f7[0x1B];
    short f312; char pad314[6]; short f31a; char pad31c[4];
    int f320;
} Obj;
extern short __fastcall fn_40cff0(int arg);
extern short g_00a5c66a;

void __fastcall t_449580(Obj *obj)
{
    int a, c, d;
    short w;
    short cx;

    if (obj->f2f6 != 0) {
        if (obj->f254 >= 0x808080) obj->f2f6 = 0;
        else obj->f254 += 0x40404;
    } else {
        if (obj->f254 < 0x202020) obj->f2f6 = 1;
        else obj->f254 += 0xFFFBFBFC;
    }

    obj->f320 += 0x400;
    d = obj->f320;
    a = (int)fn_40cff0(d);

    d = (int)obj->f312;
    a = a << 4;
    c = a;
    a = 16;
    c = c >> 14;
    a = a - c;
    c = obj->f320;
    a = a << 4;
    d = d - a;
    obj->f204 = d;

    a = (int)fn_40cff0(c);
    w = obj->f31a;
    c = a + a * 4;
    w = (short)(w << 4);
    c = c + c * 8;
    c = c << 1;
    c = c >> 10;
    a = 90 - c;
    cx = obj->f210;
    w = (short)((int)w + a);
    obj->f212 = w;
    obj->p20->f40 = cx;
    obj->p20->f42 = obj->f212;
    obj->p20->f44 = obj->f214;
    obj->p20->f44 = (short)((g_00a5c66a - 0x800) << 4);
}
