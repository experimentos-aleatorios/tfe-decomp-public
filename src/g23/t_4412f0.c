/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004412f0..0x004413c0 (TU 23, 206 B code / 208 B span).
 * - __fastcall(ecx=obj, edx=x, stack: y, p); ret 0x8.
 * - Tests bounds and entity flags, queries fn_440f70, and triggers fn_441290 when
 *   p->flags bit 0x4000 or 0x1000 matches within |obj->field_2b6 - v| <= 0x40.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
#include <windows.h>
#include <dinput.h>
#include <stdlib.h>

typedef struct Obj441290 {
    unsigned char pad0[0x248];
    unsigned int field_248;
    unsigned int field_24c;
    unsigned char pad250[0x66];
    short field_2b6;
    unsigned char pad2b8[4];
    unsigned short field_2bc;
    unsigned char pad2be[0x49];
    unsigned char field_307;
} Obj441290;

typedef struct Param4412f0 {
    unsigned int flags;
    short field4;
    short pad6;
    short field8;
    short fieldA;
} Param4412f0;

extern int __fastcall fn_440f70(Obj441290 *obj, int x, int y, Param4412f0 *p);
extern void __fastcall fn_441290(Obj441290 *obj, int idx);

int __fastcall t_4412f0(Obj441290 *obj, int x, int y, Param4412f0 *p)
{
    short v;
    if (x >= 0 && y >= 0 && (x != 0 || y != 0)) {
        if (obj != 0 && obj->field_307 != 0 && obj->field_307 <= 4 && (obj->field_248 & 0x400)) {
            if (fn_440f70(obj, x, y, p) == 0)
                return 0;
            if (p->flags & 0x4000) {
                v = p->field8;
                if (abs(obj->field_2b6 - v) <= 0x40)
                    fn_441290(obj, p->field4);
            }
            if (p->flags & 0x1000) {
                v = p->fieldA;
                if (abs(obj->field_2b6 - v) <= 0x40)
                    fn_441290(obj, p->field4);
            }
            return 0;
        }
        return fn_440f70(obj, x, y, p) != 0;
    }
    return 0;
}
