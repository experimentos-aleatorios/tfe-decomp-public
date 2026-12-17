/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0044A710..0x0044AD23 (1555 B code, 1568 B span), TU 24.
 * Semantics: entity collision/movement response. Projects two points through
 * fn_40c380, computes deltas, dispatches fn_41cb60, then handles hit/ledge/wall
 * branches updating entity position and state flags. Returns 1 if handled,
 * 0 if rejected.
 * Calling convention: __fastcall (ecx=self, edx=target), 5 stack args, ret 0x14.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
#include <stddef.h>
#include <stdlib.h>

typedef struct Vec3Out {
    int x;
    int y;
    int z;
} Vec3Out;

typedef struct LocalFrame {
    Vec3Out out0;   /* [esp+0x20] */
    int pad2c;      /* [esp+0x2c] */
    Vec3Out out1;   /* [esp+0x30] */
    int pad3c;      /* [esp+0x3c] */
} LocalFrame;

typedef struct TargetObj {
    unsigned int flags0;    /* 0x00 */
    short field_4;          /* 0x04 */
    short pad6;
    short field_8;          /* 0x08 */
    short field_a;          /* 0x0a */
    short padc;
    unsigned short field_e; /* 0x0e */
} TargetObj;

typedef struct Entity44A710 {
    unsigned char pad0[0x44];
    void *field_44;         /* 0x44 */
    unsigned char pad48[4];
    void *field_4c;         /* 0x4c */
    unsigned char pad50[0x1b0];
    int field_200;          /* 0x200 */
    int field_204;          /* 0x204 */
    int field_208;          /* 0x208 */
    unsigned char pad20c[0xc];
    short field_218;        /* 0x218 */
    short field_21a;        /* 0x21a */
    short field_21c;        /* 0x21c */
    unsigned char pad21e[0x2a];
    unsigned int field_248; /* 0x248 */
    unsigned int field_24c; /* 0x24c */
    unsigned char pad250[4];
    int field_254;          /* 0x254 */
    unsigned char pad258[0x3c];
    unsigned int field_294; /* 0x294 */
    unsigned char pad298[4];
    short field_29c;        /* 0x29c */
    short field_29e;        /* 0x29e */
    unsigned char pad2a0[8];
    short field_2a8;        /* 0x2a8 */
    unsigned char pad2aa[8];
    short field_2b2;        /* 0x2b2 */
    short field_2b4;        /* 0x2b4 */
    short field_2b6;        /* 0x2b6 */
    short field_2b8;        /* 0x2b8 */
    unsigned char pad2ba[6];
    short field_2c0;        /* 0x2c0 */
    unsigned char pad2c2[0x2a];
    unsigned char field_2ec;/* 0x2ec */
    unsigned char pad2ed[4];
    unsigned char field_2f1;/* 0x2f1 */
} Entity44A710;

extern void __fastcall fn_40c380(void *ecx, void *edx, int *out);
extern void __fastcall fn_441290(void *obj, int idx);
extern void *__fastcall fn_445950(int key);
extern int __fastcall fn_4098b0(void *actor);
extern void __fastcall fn_409ca0(void *obj, int data);
extern int __fastcall fn_41cb60(void *ecx, int edx, int a2, int a3, int a4, int a5,
                                int a6, int a7, int a8, int a9, int a10,
                                int *a11, int a12);
extern void __fastcall fn_43b0f0(void *ecx, int edx);
extern void __fastcall fn_410b30(void *self);

extern short g_00a366d0;
extern short g_00a366d2;
extern int g_00a362a8[];

int __fastcall t_44a710(Entity44A710 *self, TargetObj *target, int arg1, int arg2,
                       int arg3, int arg4, int arg5)
{
    int v10, v14, v18, v1c;
    LocalFrame l;
    int ebx_val;
    int ebp_val;
    int val;
    int tmp;
    short cx;

    fn_40c380(self, self->field_44, (int *)&l.out0);
    ebx_val = arg1;
    ebp_val = ebx_val - l.out0.x;
    v18 = l.out0.z + arg2;
    fn_40c380(self, self->field_4c, (int *)&l.out1);
    ebx_val -= l.out1.x;
    v1c = l.out1.z + arg2;
    if (l.out0.y < l.out1.y) {
        v10 = (int)self->field_2a8 - (l.out0.y >> 4);
    } else {
        v10 = (int)self->field_2a8 - (l.out1.y >> 4);
    }

    fn_441290(self, (int)target->field_4);

    self->field_248 &= 0xFFFDFFFFu;
    self->field_2b4 = 0;
    if (self->field_2ec == 0 && (self->field_248 & 0x20) == 0)
        return 0;
    if (arg3 > arg4)
        return 0;
    self->field_248 |= 0x20u;

    ebx_val = fn_41cb60(self, arg1, arg2, ebx_val, v1c, ebp_val, v18, arg3,
                        abs(self->field_204 >> 4) + 0x20,
                        v10, v10 + 0x30, &v14, 0);

    if (ebx_val != 0) {
        fn_43b0f0((void *)(ebx_val >> 4), (int)target);

        if (ebx_val & 2) {
            self->field_248 |= 0x10000u;
            if (target->flags0 & 0x10000000u) {
                self->field_248 |= 0x20000u;
                self->field_2b4 = 0x20;
            }
        } else {
            self->field_248 &= 0xFFFEFFFFu;
            if (target->flags0 & 0x80000000u) {
                self->field_248 |= 0x20000u;
                self->field_2b4 = 0x20;
            }
        }
        self->field_248 |= 0x400u;
        fn_441290(self, (int)target->field_4);

        if (ebx_val & 4) {
            self->field_2f1 = 4;
            fn_409ca0(self, 0x17);
            tmp = v14;
            self->field_24c |= 0x1000u;
            cx = (short)tmp;
            cx -= self->field_2c0;
            self->field_21a = 0;
            self->field_2b8 = 0;
            self->field_2b6 = (short)(cx - 6);
            self->field_2a8 = (short)(tmp - 5);
        } else {
            g_00a366d0 = 0;
            g_00a366d2 = 0;
            if (self->field_2ec != 0)
                val = (int)self->field_2b2;
            else
                val = (int)self->field_2b6;
            tmp = v14;
            if (val > tmp) {
                if ((target->flags0 & 0xD8000000u) == 0) {
                    if (val - tmp > 0xFA)
                        g_00a366d2 = (short)(val - tmp - 0xFA);
                    if (val - tmp > 0x1F4)
                        g_00a366d0 = (short)((val - tmp - 0x1F4) / 4);
                }
            }
            self->field_29c = (short)(self->field_200 >> 8);
            self->field_29e = (short)(self->field_208 >> 8);
            self->field_204 = -((tmp << 4) + arg5);
            self->field_2b6 = (short)tmp;
            self->field_21a = 0;
            self->field_21c = 0;
            self->field_218 = 0;
            self->field_2b8 = 0;
            fn_4098b0(self);
        }

        self->field_294 &= 0xFFFFE7FFu;
        self->field_248 &= 0xFFFFFFDFu;
        fn_410b30(self);
        return 1;
    }

    if (target->flags0 & 0x1000u) {
        int limit = (int)target->field_a - (int)((target->flags0 >> 23) & 0x20u);
        if (arg3 < limit) {
            if (arg4 + 0x20 >= limit) {
                self->field_248 |= 0x10400u;
                fn_441290(self, (int)target->field_4);
                g_00a366d0 = 0;
                g_00a366d2 = 0;
                if (self->field_2ec != 0)
                    val = (int)self->field_2b2;
                else
                    val = (int)self->field_2b6;
                if (val > (int)target->field_a) {
                    if ((target->flags0 & 0xD8000000u) == 0) {
                        if (val - (int)target->field_a > 0xFA)
                            g_00a366d2 = (short)(val - (int)target->field_a - 0xFA);
                        if (val - (int)target->field_a > 0x1F4)
                            g_00a366d0 = (short)((val - (int)target->field_a - 0x1F4) / 4);
                    }
                }
                self->field_29c = (short)(self->field_200 >> 8);
                self->field_29e = (short)(self->field_208 >> 8);
                self->field_204 = -(((int)target->field_a << 4) + arg5);
                self->field_21a = 0;
                self->field_21c = 0;
                self->field_218 = 0;
                self->field_2b6 = target->field_a;
                self->field_2b8 = 0;
                fn_4098b0(self);
                self->field_294 &= 0xFFFFE7FFu;
                self->field_248 &= 0xFFFFFFDFu;
                fn_410b30(self);
                if (target->flags0 & 0x10000000u) {
                    self->field_248 |= 0x20000u;
                    self->field_2b4 = 0x20;
                }
                return 1;
            }
        }
        if (arg4 >= (int)target->field_a)
            self->field_254 = g_00a362a8[(unsigned short)target->field_e];
    }

    if (target->flags0 & 0x4000u) {
        if (fn_445950(target->field_4) != 0)
            return 0;
        {
            int limit = (int)target->field_8 - (int)((target->flags0 >> 26) & 0x20u);
            if (arg3 < limit) {
                val = abs(self->field_204 >> 4) + 0x20;
                if (val >= limit) {
                    {
                        unsigned int f = self->field_248;
                        f &= 0xFFFEFFFFu;
                        f |= 0x400u;
                        self->field_248 = f;
                    }
                    fn_441290(self, (int)target->field_4);
                    g_00a366d0 = 0;
                    g_00a366d2 = 0;
                    if (self->field_2ec != 0)
                        val = (int)self->field_2b2;
                    else
                        val = (int)self->field_2b6;
                    if (val > (int)target->field_8) {
                        if ((target->flags0 & 0xD8000000u) == 0) {
                            if (val - (int)target->field_8 > 0xFA)
                                g_00a366d2 = (short)(val - (int)target->field_8 - 0xFA);
                            tmp = val - (int)target->field_8;
                            if (tmp > 0x1F4)
                                g_00a366d0 = (short)((tmp - 0x1F4) / 4);
                        }
                    }
                self->field_29c = (short)(self->field_200 >> 8);
                self->field_29e = (short)(self->field_208 >> 8);
                self->field_204 = -(((int)target->field_8 << 4) + arg5);
                self->field_21a = 0;
                self->field_21c = 0;
                self->field_218 = 0;
                self->field_2b6 = target->field_8;
                self->field_2b8 = 0;
                    fn_4098b0(self);
                    self->field_294 &= 0xFFFFE7FFu;
                    self->field_248 &= 0xFFFFFFDFu;
                    fn_410b30(self);
                    if (target->flags0 & 0x80000000u) {
                        self->field_248 |= 0x20000u;
                        self->field_2b4 = 0x20;
                    }
                    return 1;
                }
            }
        }
    }

    return 0;
}
