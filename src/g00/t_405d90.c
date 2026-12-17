/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00405d90..0x00405e20 (TU 0)
 */
typedef struct S405d90 {
    int field_0;
    int field_4;
} S405d90;

extern int __fastcall fn_458320(int a, int b);
extern int __fastcall fn_458330(int a, int b, int c);

int __fastcall t_405d90(int unused, int a2, S405d90 *a3)
{
    int v;
    int page;
    int i;

    v = a3->field_4;
    if (((int (__fastcall *)(unsigned char, int, int))fn_458330)(2, (int)a3, 0) == 0)
        return 0;

    page = (v + 0x7FF) / 2048;
    i = 10;
    if (fn_458330(page, a2, 0x80) == 0) {
        goto Ltest;
Lbody:
        i--;
        if (fn_458330(page, a2, 0x80) != 0)
            goto drain;
Ltest:
        if (i != 0)
            goto Lbody;
    }
drain:
    while (fn_458320(1, 0) > 0)
        ;

    return v;
}
