/*
 * probes/r_450490/cand.c -- Clean C reconstruction of 0x00450490 (101 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00450490 (TU 26, GAME).
 * - Semantics: Computes a randomized angle/value from owner, stores it into
 *   the entity at +0x3E, then computes sin/cos-scaled components stored at
 *   +0x24/+0x28.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct ValueOwner {
    char pad[0];
} ValueOwner;

typedef struct Entity450490 {
    char pad0[0x24];
    short field_24;
    short pad26;
    short field_28;
    char pad2A[0x14];
    short field_3E;
} Entity450490;

extern short __fastcall fn_41ad00(ValueOwner *owner);
extern int __fastcall fn_418d80(void);
extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);

void __fastcall t_450490(ValueOwner *owner, Entity450490 *ent, int scale)
{
    int angle;
    int tmp;

    angle = (unsigned short)fn_41ad00(owner);

    tmp = fn_418d80();
    angle = angle + ((tmp & 0x1f) << 16) - 0xF4000;

    tmp = fn_418d80();
    scale = scale + (tmp & 7);

    ent->field_3E = (short)angle;

    ent->field_24 = (short)(((int)fn_40cff0(angle) * scale) >> 14);
    ent->field_28 = (short)(((int)fn_40d010(angle) * scale) >> 14);
}
