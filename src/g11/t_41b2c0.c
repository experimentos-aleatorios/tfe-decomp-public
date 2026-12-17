/* PORT NOTES */
#include <stdio.h>

extern const char g_004b335c[];
extern const char g_004b3368[];

extern int __fastcall fn_458320(void *a, void *b);
extern int __fastcall fn_458330(int h, void *buf, int size);

unsigned char __fastcall t_41b2c0(int arg)
{
    unsigned char acc = 0x0f;
    char name[0x28];
    char path[0x80];
    unsigned char record[0x200];
    int h;
    unsigned char t;

    sprintf(path, g_004b3368, arg);
    if (!fn_458320(path, name)) goto ret_acc;

    for (;;) {
        sprintf(path, g_004b335c, arg, name);
        h = fn_458320(path, (void *)1);
        if (h == -1) goto ret_0;
        if (fn_458330(h, record, 0x80) != 0x80) { ((int (__fastcall *)(void *))fn_458320)(h); goto ret_0; }
        t = record[3];
        acc -= t;
        ((int (__fastcall *)(void *))fn_458320)(h);
        if (!(((int (__fastcall *)(void *))fn_458320)(name))) goto ret_acc;
    }
ret_0:
    return 0;
ret_acc:
    return acc;
}
