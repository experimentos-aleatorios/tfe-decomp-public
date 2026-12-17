#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <io.h>
#include <fcntl.h>
#include <stddef.h>
typedef struct AnimInfo { unsigned int field0; unsigned int field4; short field8; unsigned char padA[26]; } AnimInfo;
typedef struct Obj44ba80 { unsigned char pad0[0x228]; short field228; unsigned char pad22A[2]; short field22C; unsigned char pad22E[0x1A]; unsigned char field248; unsigned char pad249[3]; unsigned int field24C; unsigned char pad250[0xB4]; unsigned char field304; } Obj44ba80;
extern AnimInfo *g_00a2fa00;
extern short g_00a37c8a;
extern unsigned char *g_00a35f98;
extern int __fastcall fn_415be0(int search);
extern int __fastcall fn_415c10(void);
extern void __fastcall fn_418ae0(void *obj, int flags, void *extra);
extern int __fastcall fn_41da60(int id, int a, void *buf);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern int __fastcall fn_44e010(void *obj, void *buf);
int __fastcall t_44ba80(Obj44ba80 *obj)
{
    char buf[0x80];
    unsigned char *table;
    int result;
    int ret;
    short *p228;
    unsigned int idx;
    unsigned int si;
    table = g_00a35f98 + 4;
    result = 0;
    p228 = &obj->field228;
    { int v; v = ((int)obj->field22C / 512) * 512; v = v / 8; idx = v - ((int)*p228 / 512); }
    { unsigned short off; off = *(unsigned short *)(table + idx * 2); table += off; }
    ret = fn_44e010(obj, buf);
    if (ret == 0) goto done;
    if (obj->field304 == 0x51) { fn_415c10(); return 1; }
    si = *(unsigned short *)table; table += 2;
    if (si != 0xFFFF) {
        do {
            AnimInfo *ai = g_00a2fa00;
            if (ai[si].field4 & 0x20000000) {
                int r = fn_41da60((int)si, ret, buf);
                if (r != 0) {
                    AnimInfo *ai2 = g_00a2fa00;
                    if ((ai2[si].field8 & 0x1000) == 0) {
                        if (r & 1) { fn_418ae0((void *)si, 0x82, (void *)p228); result |= 1; }
                    }
                    if (obj->field248 & 1) {
                        if ((r & 8) && (r & 2)) result |= fn_415be0(r >> 16);
                        if (r & 4) result |= 2;
                    }
                }
            }
            si = *(unsigned short *)table; table += 2;
        } while (si != 0xFFFF);
    }
done:
    if (result & 2) {
        unsigned int f = obj->field24C;
        if ((f & 4) == 0) { f |= 4; obj->field24C = f; fn_42e740((int)g_00a37c8a, 0x2666, 2, 0); }
    }
    return result & 1;
}
