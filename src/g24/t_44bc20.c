/*
 * PORT NOTES: t_44bc20 (PC.EXE 0x0044bc20, GAME/TU 24)
 * __fastcall ecx=obj. MSVC 5.0 SP3 /Gr /O2 /c.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
typedef int s32;

typedef struct Obj44bc20 {
    u8  pad0[0x30];
    void *arr30[0x72];
    void *f1f8;
    u8  pad1fc[0x2c];
    u8  f228[2];
    s16 f22a;
    u8  pad22c[0x1c];
    u32 f248;
    u32 f24c;
    u8  pad250[4];
    u32 f254;
    u8  pad258[0x68];
    s16 f2c0;
    u8  pad2c2[0x32];
    u8  f2f4;
    u8  pad2f5[4];
    u8  f2f9;
    u8  pad2fa[7];
    u8  f301;
} Obj44bc20;

extern u32 *g_004b5c58;
extern s16  g_004c6558;
extern struct G6560 { u8 pad[0x2ED]; u8 f2ed; u8 pad2ee[0x18]; u8 f305; } *g_004c6560;

extern void __fastcall fn_40c460(void *a, void *b);
extern void __fastcall fn_41f4e0(Obj44bc20 *obj);
extern void __fastcall fn_41f7b0(Obj44bc20 *obj);
extern void __fastcall fn_41fbe0(void);
extern int  __fastcall fn_44ba80(Obj44bc20 *obj);
extern void __fastcall fn_450540(Obj44bc20 *obj, void *a, u32 b, u32 c);

void __fastcall t_44bc20(Obj44bc20 *obj)
{
    u32 flags248;
    void *f1f8;

    flags248 = obj->f248;
    if (!(flags248 & 0x40000)) {
        return;
    }
    if (flags248 & 0x780000) {
        return;
    }

    if (obj->f24c & 0xA) {
        f1f8 = obj->f1f8;
        if (f1f8 != 0) {
            u32 idx;
            idx = obj->f301;
            if (obj->arr30[idx] != 0) {
                fn_40c460(f1f8, obj->f228);
                if (obj->f2c0 <= 0x32) {
                    obj->f22a = (s16)(obj->f22a - 50);
                }
                if (obj->f24c & 2) {
                    if (obj->f248 & 1) {
                        fn_41fbe0();
                        if (fn_44ba80(obj)) {
                            obj->f24c &= 0xFFFFFFF5u;
                        }
                    } else {
                        if (fn_44ba80(obj)) {
                            obj->f24c &= 0xFFFFFFF5u;
                        } else {
                            u8 *g = (u8 *)g_004c6560;
                            if (g[0x2ED] == 0) {
                                u8 b;
                                b = g[0x305];
                                if (b != 0x10 && b != 0x11 && b != 0x13) {
                                    fn_41f7b0(obj);
                                }
                            }
                        }
                    }
                }
                if (obj->f24c & 8) {
                    u32 c;
                    u8 al248;
                    fn_450540(obj, obj->f228, obj->f254, (u32)obj->f2f4);
                    c = obj->f24c;
                    al248 = (u8)obj->f248;
                    c &= 0xFFFFFFF5u;
                    obj->f24c = c;
                    if (al248 & 1) {
                        u32 *p = g_004b5c58;
                        u32 v = *p;
                        if (!(v & 0x01000000)) {
                            if (!(v & 8)) {
                                u8 f = obj->f2f9;
                                if (f == 2 || f == 3 || f == 4 || f == 5 || f == 0xC || f == 0xD || f == 0xE || f == 0xF) {
                                    if (g_004c6558 != 0xF)
                                        goto skip_dec;
                                }
                                *(u16 *)((u8 *)p + (u32)obj->f2f9 * 2 + 0x18) = (u16)(*(u16 *)((u8 *)p + (u32)obj->f2f9 * 2 + 0x18) - 1);
                            skip_dec:
                                ;
                            }
                        }
                    }
                }
            }
        }
    }
    fn_41f4e0(obj);
}
