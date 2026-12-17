#include <stdio.h>
#include <string.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040f9a0 (TU 0 / GAME, 670 B).
 * - Signature: void __fastcall t_40f9a0(Obj441290 *obj, unsigned int *req)
 * - MSVC 5.0 SP3 /nologo /Gr /O2 /c
 */
#include <stdlib.h>
#pragma intrinsic(abs)

typedef struct Obj441290 {
    unsigned char pad0[0x220];
    unsigned short field_220;
    unsigned char pad222[2];
    unsigned short field_224;
    unsigned char pad226[0x22];
    unsigned int field_248;
    unsigned int field_24c;
    unsigned char pad250[4];
    unsigned int field_254;
    unsigned char pad258[0x5a];
    unsigned short field_2b2;
    unsigned char pad2b4[2];
    short field_2b6;
    short field_2b8;
    unsigned short field_2ba;
    unsigned short field_2bc;
    unsigned char pad2be[2];
    unsigned short field_2c0;
    unsigned char pad2c2[0x2a];
    unsigned char field_2ec;
    unsigned char pad2ed[0x1a];
    unsigned char field_307;
} Obj441290;

extern short g_004c6558;
extern unsigned int g_00a362a8[];

extern void __fastcall fn_441290(Obj441290 *obj, int idx);
extern void __fastcall fn_40bb70(Obj441290 *obj);
extern void *__fastcall fn_445950(unsigned short key);
extern void __fastcall fn_435050(Obj441290 *obj);

void __fastcall t_40f9a0(Obj441290 *obj, unsigned int *req)
{
    unsigned int flags;
    short oldX;
    int limit;
    short oldY;
    int distX;
    int distY;

    limit = 0x30;
    flags = obj->field_248;
    oldX = obj->field_2b6;
    oldY = obj->field_2b8;
    if (flags & 0x4000)
        limit = 0x80;
    flags &= ~0x30000u;
    obj->field_248 = flags;

    distX = 0x186a0;
    distY = 0x186a0;

    if (req[0] & 0x4000)
        distY = abs((int)oldX - (int)((short *)req)[4]);

    if (req[0] & 0x1000)
        distX = abs((int)oldX - (int)((short *)req)[5]);

    if (distX <= limit) {
        if (req[0] & 0x10000000u) {
            flags |= 0x20000;
            obj->field_248 = flags;
        }
        flags = obj->field_248;
        flags |= 0x10000;
        obj->field_248 = flags;
        fn_441290(obj, (int)((short *)req)[2]);
        obj->field_2b6 = ((unsigned short *)req)[5];
        {
            unsigned short idx = ((unsigned short *)req)[7];
            obj->field_254 = g_00a362a8[idx];
        }
    } else if (distY <= limit) {
        if (req[0] & 0x80000000u) {
            flags |= 0x20000;
            obj->field_248 = flags;
        }
        fn_441290(obj, (int)((short *)req)[2]);
        obj->field_2b6 = ((unsigned short *)req)[4];
        {
            unsigned short idx = ((unsigned short *)req)[6];
            obj->field_254 = g_00a362a8[idx];
        }
    } else if ((req[0] & 0x1000) && oldX >= ((short *)req)[5]) {
        if ((flags & 0x4000) && !(flags & 0x2000000)) {
            fn_441290(obj, (int)((short *)req)[2]);
            {
                unsigned short idx = ((unsigned short *)req)[7];
                obj->field_254 = g_00a362a8[idx];
            }
            return;
        }
        flags |= 0x10000;
        obj->field_2b6 = ((unsigned short *)req)[5];
        obj->field_248 = flags;
        fn_441290(obj, (int)((short *)req)[2]);
        {
            unsigned short idx = ((unsigned short *)req)[7];
            obj->field_254 = g_00a362a8[idx];
        }
    } else if (req[0] & 0x4000) {
        if ((flags & 0x4000) && !(flags & 0x2000000)) {
            fn_441290(obj, (int)((short *)req)[2]);
            {
                unsigned short idx = ((unsigned short *)req)[6];
                obj->field_254 = g_00a362a8[idx];
            }
            return;
        }
        obj->field_2b6 = ((unsigned short *)req)[4];
        fn_441290(obj, (int)((short *)req)[2]);
        {
            unsigned short idx = ((unsigned short *)req)[6];
            obj->field_254 = g_00a362a8[idx];
        }
    }

    {
        int diff = (int)oldY + (int)oldX - (int)(short)obj->field_2b6;
        if (diff > 0x30) {
            fn_40bb70(obj);
            obj->field_2ec = 1;
            obj->field_2c0 = 0xc8;
            obj->field_2b2 = oldX + oldY;
            obj->field_224 = 0;
            obj->field_2ba = oldX + oldY - obj->field_2b6;
            obj->field_2b8 = obj->field_2ba;
            obj->field_220 = 0;
            if (obj->field_248 & 1) {
                void *p = fn_445950(obj->field_2bc);
                if (p)
                    ((unsigned char *)p)[0x7b] |= 8;
            }
        }
    }

    if (g_004c6558 == 5 || g_004c6558 == 0xd) {
        if (obj->field_248 & 1)
            fn_435050(obj);
    }
}
