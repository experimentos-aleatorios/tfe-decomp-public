/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044fdf0 (TU 26, GAME), __fastcall(obj).
 * - Copies 16-byte camera/object pose block from g_00a36024[obj->field156].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct R44fdf0Obj {
    union {
        struct {
            short w0;
            short w2;
            short w4;
            char  pad06[2];
            short val8;
            short valA;
            short valC;
            char  pad0E[2];
        } s;
        struct {
            int f0;
            int f4;
            int f8;
            int fC;
        } d;
    } u;
    short val10;
    short val12;
    char  pad14[0x130 - 0x14];
    int   field130;
    char  pad134[0x154 - 0x134];
    unsigned short flags154;
    short field156;
    int   field158;
    int   field15C;
} R44fdf0Obj;

typedef struct R44fdf0Cam {
    char  pad000[0x248];
    unsigned char flags248;
    char  pad249[0x294 - 0x249];
    unsigned int  flags294;
    char  pad298[0x2ec - 0x298];
    unsigned char field2EC;
} R44fdf0Cam;

typedef struct R44fdf0Pose {
    int f0;
    int f4;
    int f8;
    int fC;
    int pad10;
} R44fdf0Pose;

extern int g_004c6538;
extern R44fdf0Cam *g_004c6560;
extern short g_00a371dc;
extern unsigned short g_00a692c4;
extern unsigned short g_00a692c8;
extern unsigned int g_00a692cc;
extern unsigned int g_00a692d4;
extern unsigned int g_00a692d8;
extern unsigned int g_00a692dc;
extern int g_00a69284;
extern int g_00a366bc;
extern R44fdf0Pose g_00a36024[];

extern void __fastcall fn_42c140(void);
extern void __fastcall fn_4409f0(int value);
extern int __fastcall fn_44f870(int a, int b, int shift);
extern void __fastcall fn_44fae0(R44fdf0Obj *obj);
extern int __fastcall fn_44fc70(R44fdf0Obj *obj);
extern void __fastcall fn_44fd50(R44fdf0Obj *obj);

void __fastcall t_44fdf0(R44fdf0Obj *obj)
{
    R44fdf0Cam *cam;
    unsigned short f;

    f = obj->flags154;
    if (f & 4) {
        obj->u.s.valA = (short)fn_44f870(obj->val12, obj->u.s.valA, obj->field130);
        obj->u.s.val8 = (short)fn_44f870(obj->val10, obj->u.s.val8, obj->field130);
        fn_44fae0(obj);
        return;
    }

    if (f & 0x50) {
        cam = g_004c6560;
        if (!(cam->flags294 & 0x1000) &&
            !(cam->flags248 & 0x20) &&
            cam->field2EC == 0) {
            if (f & 0x40) {
                if (fn_44fc70(obj) == 0) {
                    obj->flags154 &= 0x7FAF;
                }
                if (obj->field158 != 0) {
                    fn_44fae0(obj);
                    return;
                }
                obj->flags154 &= 0x7FAF;
                fn_44fae0(obj);
                return;
            } else {
                if (g_004c6538 > obj->field158 || g_00a69284 != 0) {
                    goto do_camera;
                }
                if (g_004c6538 < obj->field15C) {
                    goto do_fd50;
                }
                obj->u.d.f0 = g_00a36024[obj->field156].f0;
                obj->u.d.f4 = g_00a36024[obj->field156].f4;
                obj->u.d.f8 = g_00a36024[obj->field156].f8;
                obj->u.d.fC = g_00a36024[obj->field156].fC;
                fn_44fae0(obj);
                return;
            }
        }
        goto do_fd50;
    }
    goto do_fd50;

do_camera:
    fn_42c140();
    obj->flags154 |= 0x300;
    f = obj->flags154;
    if (g_00a371dc != 0x81) {
        obj->u.s.w0 = (short)g_00a692c4;
        obj->u.s.w2 = (short)g_00a692c8;
        obj->u.s.w4 = (short)-(int)g_00a692cc;
        obj->u.s.val8 = (short)g_00a692d4;
        obj->u.s.valA = (short)g_00a692d8;
        obj->u.s.valC = (short)g_00a692dc;
    }
    obj->flags154 = f & 0x7FAF;
    fn_4409f0(g_00a366bc);
    fn_44fae0(obj);
    return;

do_fd50:
    fn_44fd50(obj);
    fn_44fae0(obj);
}
