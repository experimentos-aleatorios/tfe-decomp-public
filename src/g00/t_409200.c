/*
 * src/g00/t_409200.c -- Clean C reconstruction of 0x00409200
 * (game exe VA 0x00409200..0x004094c0, 698 B code / 704 B span, TU 0, GAME).
 *
 * PORT NOTES:
 * - __fastcall state-machine advance on Obj409200 (ecx = obj).
 * - Returns g_004c6540 (cached in edi for the whole function).
 * - Root cause of the final 1-byte wall (target `mov eax,[esi+0x248]` dead load
 *   vs built `mov edi,[esi+0x248]`): the original tail block reads obj->f248
 *   through a *masked* condition with identical branch arms,
 *   `if (obj->f248 & 0x4000) { return result; }`. MSVC 5.0 SP3 folds the
 *   identical arms away but keeps the masked dword load as a dead
 *   `mov eax,[esi+0x248]` artifact. Semantics unchanged (both arms return
 *   g_004c6540).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (704/704 B span, differing=0, relocs=24 exact),
 *   lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef unsigned char u8;
typedef unsigned int u32;
typedef short s16;

typedef struct Obj409200 {
    u8  pad0[0x9c];
    int f9c;
    int fa0;
    u8  pad_a4[0x248 - 0xa4];
    u32 f248;
    u32 f24c;
    u8  pad250[0x2c0 - 0x250];
    s16 f2c0;
    u8  pad2c2[0x2f1 - 0x2c2];
    u8  f2f1;
    u8  f2f2;
    u8  pad2f3[0x302 - 0x2f3];
    u8  f302;
    u8  f303;
    u8  f304;
    u8  f305;
    u8  f306;
    u8  pad307[0x309 - 0x307];
    u8  f309;
} Obj409200;

extern int g_004c6540;
extern unsigned int *g_004b5c58;
extern short g_00a37c42;

extern void __fastcall fn_4095f0(Obj409200 *obj, int a2, int a3);
extern void __fastcall fn_4096c0(Obj409200 *obj);
extern void __fastcall fn_409ca0(Obj409200 *obj, int code);
extern void __fastcall fn_40a280(Obj409200 *obj, int flag);
extern void __fastcall fn_40a2e0(Obj409200 *obj);
extern void __fastcall fn_40cee0(Obj409200 *obj, int a2, int a3, int a4);
extern void __fastcall fn_410f60(Obj409200 *obj, int idx);

int __fastcall t_409200(Obj409200 *obj)
{
    int result = g_004c6540;

    if (obj->f306 != 0) {
        u32 flags = obj->f248;
        u8 one = 1;
        if ((flags & 0x4000) == 0) {
            fn_40a2e0(obj);
            if (obj->f248 & 1) {
                u8 v = obj->f306;
                if (v == 6)
                    fn_40a280(obj, 0);
                else if (v == 7)
                    fn_40a280(obj, 1);
            }
        }
        obj->f303 = 0;
        obj->f302 = 0;
        obj->f309 = 0;
        fn_4096c0(obj);
        fn_410f60(obj, 0);
        if (obj->f2c0 <= 0x32) {
            obj->f306 = 20;
            obj->f305 = 20;
            fn_409ca0(obj, 20);
            return result;
        }
        obj->f306 = 0;
        if (obj->f2f1 != 0) {
            obj->f2f1 = one;
            fn_409ca0(obj, 0x17);
            obj->f24c |= 0x1000;
            return result;
        }
        obj->f305 = 0;
        fn_409ca0(obj, 0);
        return result;
    } else {
        u8 cl = obj->f2f1;
        u8 one = 1;
        u8 dl = 2;
        cl &= 3;

        if (cl == 0) {
            u8 f2f2 = obj->f2f2;
            if (f2f2 == 0 || f2f2 == 1 || f2f2 == 2 || f2f2 == 3) {
                if ((*g_004b5c58 & 0x40000) == 0 && (obj->f248 & 1)) {
                    u8 f302 = obj->f302;
                    if (f302 == one) {
                        if (obj->f303 != one) {
                            obj->f303 = one;
                            fn_410f60(obj, 0);
                            fn_409ca0(obj, 10);
                            fn_4095f0(obj, result, 0);
                            return result;
                        }
                        goto finish;
                    } else if (f302 == dl) {
                        if (obj->f303 != dl) {
                            obj->f303 = dl;
                            fn_410f60(obj, 0);
                            fn_409ca0(obj, 11);
                            fn_4095f0(obj, result, 0);
                            return result;
                        }
                        goto finish;
                    } else {
                        if (f302 == 0) {
                            u8 f303 = obj->f303;
                            if (f303 == one || f303 == dl) {
                                if (f303 == one) {
                                    fn_40cee0(obj, obj->fa0, (int)g_00a37c42, 0x1333);
                                } else {
                                    fn_40cee0(obj, obj->f9c, (int)g_00a37c42, 0x1333);
                                }
                            }
                        }
                        if (obj->f302 == 0) {
                            if (obj->f303 != 0) {
                                obj->f303 = 0;
                                fn_410f60(obj, 0);
                                fn_409ca0(obj, 0);
                                return result;
                            }
                            if (obj->f248 & 0x4000) {
                                return result;
                            }
                        }
                        return result;
                    }
                }
                return result;
            }
        }

    other_dir:
        if (obj->f302 != 0) {
            if (cl == 0) goto finish;
            obj->f2f1 = dl;
            if (obj->f304 == 0x18) goto finish;
            fn_409ca0(obj, 0x18);
            fn_4095f0(obj, result, 0);
            return result;
        } else {
            if (cl == 0) goto finish;
            obj->f2f1 = one;
            if (obj->f304 == 0x17) goto finish;
            fn_409ca0(obj, 0x17);
            obj->f24c |= 0x1000;
            goto finish;
        }

    finish:
        fn_4095f0(obj, result, 0);
        return result;
    }
}
