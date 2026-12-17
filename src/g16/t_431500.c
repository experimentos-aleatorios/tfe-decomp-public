/*
 * src/g16/t_431500.c -- Clean C reconstruction of 0x00431500 (686 B code / 688 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00431500..0x004317b0 (TU 16, GAME).
 * - Semantics: 3D actor target acquisition loop — iterates active g_00a2d660 objects,
 *   clears bit 0x80000 in flags24c, filters by flags248/flags24c/flags250/id2f2,
 *   computes horizontal & vertical aim angles via fn_41ae90/fn_41ae40 and cone checks
 *   via fn_44bed0, tracks closest valid target in g_00a3724c/g_00a37248/g_00a371f0/g_00a3720c
 *   (or outputs hit point via fn_441530 / triggers fn_4302d0 when g_00a68fc2 == 3),
 *   marks final target with flags24c |= 0x80000, and returns (foundFlag == 1).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Object {
    unsigned char pad0[0x30];
    void *field30;
    unsigned char pad34[0x60 - 0x34];
    void *field60;
    void *field64;
    unsigned char pad68[0x200 - 0x68];
    int field200;
    unsigned char pad204[0x208 - 0x204];
    int field208;
    unsigned char pad20c[0x248 - 0x20c];
    unsigned int flags248;
    unsigned int flags24c;
    unsigned int flags250;
    unsigned char pad254[0x2d2 - 0x254];
    short field2d2;
    short field2d4;
    unsigned char pad2d6[0x2f2 - 0x2d6];
    unsigned char id2f2;
} Object;

extern int g_004c651c;
extern Object *g_00a2d660[];
extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;
extern short g_00a2d8a0;
extern short g_00a2d8a4;
extern short g_00a2d8a8;
extern short g_00a371f0;
extern short g_00a3720c;
extern int g_00a37248;
extern Object *g_00a3724c;
extern short g_00a68fc2;

extern void __fastcall fn_40c460(void *src, short *dst);
extern int __fastcall fn_41ad00(Object *owner);
extern int __fastcall fn_41ae40(int x);
extern int __fastcall fn_41ae90(int dx, int dy);
extern void __fastcall fn_4302d0(int a, Object *self, Object *other, void *src, int a3, int a4, int off);
extern int __fastcall fn_441530(int x);
extern int __fastcall fn_44bed0(int b, int a, int c, int d);

int __fastcall t_431500(Object *self, int a2, int limitDist, short *vec, short *out)
{
    Object *selfSave;
    short foundFlag;
    Object **pObj;
    int i;
    int a2Save;
    int ad00ret;
    int bx;
    short pos[3];

    g_00a2d880 = vec[0];
    g_00a2d884 = vec[1];

    selfSave = self;
    foundFlag = 0;
    g_00a2d888 = vec[2];
    a2Save = a2;
    ad00ret = fn_41ad00(self);

    i = 0;
    if (g_004c651c <= 0) {
        goto done;
    }
    pObj = g_00a2d660;

    while (1) {
        Object *obj = *pObj;
        int dx, dy, distSq, angle, angle2;
        int scaled;

        if (obj != 0) {
            obj->flags24c &= 0xfff7ffff;
            if (!(obj->flags248 & 0x32780000)) {
                if (!(obj->flags24c & 0x20020000)) {
                    if (!(obj->flags250 & 0x3000)) {
                        if (obj->id2f2 != 0x28) {
                            if (obj->field64 != 0) {
                                fn_40c460(obj->field64, pos);
                            } else {
                                fn_40c460(obj->field30, pos);
                            }

                            dx = (selfSave->field200 - obj->field200) >> 8;
                            dy = (selfSave->field208 - obj->field208) >> 8;
                            distSq = dx * dx + dy * dy;
                            angle2 = fn_41ae90(dx, dy) - 0x800;
                            scaled = (a2Save << 15) / 180;
                            angle2 = angle2 << 4;

                            if (fn_44bed0(ad00ret, angle2, scaled, distSq) != 0) {
                                int dy2;
                                dy2 = vec[1] - pos[1];
                                bx = (fn_41ae90(fn_41ae40(distSq), dy2) - 0x400) << 4;

                                if (obj->field60 != 0) {
                                    fn_40c460(obj->field60, pos);
                                }

                                g_00a2d890 = pos[0];
                                g_00a2d894 = pos[1];
                                g_00a2d898 = pos[2];

                                if (fn_44bed0(0, bx, 0x2000, distSq) != 0) {
                                    if (distSq < limitDist) {
                                        if (fn_441530(4) != 0) {
                                            if (foundFlag == 0) foundFlag = 1;
                                            out[0] = g_00a2d8a0;
                                            out[1] = g_00a2d8a4;
                                            out[2] = g_00a2d8a8;
                                        } else if (g_00a68fc2 == 3) {
                                            angle = angle2 + 0x9c4;
                                            selfSave->field2d4 = (short)bx;
                                            foundFlag = 2;
                                            selfSave->field2d2 = (short)angle;
                                            fn_4302d0(0, obj, selfSave, 0, 0, 0, 3);
                                        } else {
                                            angle = angle2 + 0x9c4;
                                            limitDist = distSq;
                                            g_00a3724c = obj;
                                            g_00a37248 = distSq;
                                            g_00a371f0 = (short)angle;
                                            g_00a3720c = (short)bx;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        i++;
        pObj++;
        if (i >= g_004c651c) break;
    }

done:
    if (g_00a3724c != 0) {
        g_00a3724c->flags24c |= 0x80000;
    }
    return foundFlag == 1;
}
