/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042fc40..0x0042fccf (143 B code / 144 B span, TU 14).
 * - Semantics: __fastcall(ecx=this, edx=param2, stack param3). If
 *   param2->type30 != 0x88 returns 0. Otherwise sets this->byte2ED to
 *   0x14 (and calls fn_430580) when this->flags248 bit 0 is set, else
 *   0x28; calls fn_430790(this, 0, 0x24, param2+0x0C); stores
 *   param3->byte46-1 into this->byte2FA; calls fn_433a50(this,
 *   param3->byte46-1, -0x8000, -0x6100) and, if it returns a non-null
 *   object whose byte46 != 1, calls fn_424b60(this, 0x1F, 0x808080,
 *   obj->byte46-1); returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Obj42fc40 {
    u8 pad0[0x248];
    u32 flags248;
    u8 pad24C[0xA1];
    u8 byte2ED;
    u8 pad2EE[0xC];
    u8 byte2FA;
} Obj42fc40;

typedef struct Param2_42fc40 {
    u8 pad0[0x30];
    u8 type30;
} Param2_42fc40;

typedef struct Param3_42fc40 {
    u8 pad0[0x46];
    u8 byte46;
} Param3_42fc40;

typedef struct Ret46_42fc40 {
    u8 pad0[0x46];
    u8 byte46;
} Ret46_42fc40;

extern void __fastcall fn_430580(Obj42fc40 *obj);
extern void __fastcall fn_430790(Obj42fc40 *obj, int a2, int a3, int a4, void *p);
extern Ret46_42fc40 *__fastcall fn_433a50(Obj42fc40 *obj, u8 val, int lo, int hi);
extern void __fastcall fn_424b60(Obj42fc40 *obj, int a2, int a3, int a4);

int __fastcall t_42fc40(Obj42fc40 *obj, Param2_42fc40 *p2, Param3_42fc40 *p3)
{
    Ret46_42fc40 *r;

    if (p2->type30 == 0x88) {
        if (obj->flags248 & 1) {
            fn_430580(obj);
            obj->byte2ED = 0x14;
        } else {
            obj->byte2ED = 0x28;
        }

        fn_430790(obj, 0, 0, 0x24, (void *)((u8 *)p2 + 0x0C));

        {
            u8 v = p3->byte46;
            v--;
            obj->byte2FA = v;
            r = fn_433a50(obj, v, -0x8000, -0x6100);
        }

        if (r != 0) {
            if (r->byte46 != 1) {
                fn_424b60(obj, 0x1F, 0x808080, (u32)r->byte46 - 1);
            }
        }

        return 1;
    }
    return 0;
}
