/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0040d690 (TU 0, GAME region), 154 B code / 160 B span.
 * __fastcall: a in ECX, b in EDX, c on stack; ret 0x4.
 * Computes a scaled interpolation using fn_40cff0/fn_40d010 trig helpers.
 * Branch on (a<<5) < 0x4000 selects different formula path.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);

int __fastcall t_40d690(int a, int b, int c)
{
    int ebp;
    int ebx;
    int tmp;
    int esi;
    int cval;

    ebp = 0x400;
    cval = c;
    tmp = b + b;
    a = a << 5;
    ebx = cval + cval + 0x200;
    ebp = ebp - ebx;
    ebx = ebx - tmp;

    esi = 0x2000 - ((int)fn_40cff0(a) / 2);

    if (a < 0x4000) {
        int eax;
        eax = (int)fn_40d010(a);
        esi = esi * ebx;
        eax = eax * tmp;
        return (eax + esi + 0x2000) >> 14;
    } else {
        short r;
        int eax;
        int t;
        r = fn_40cff0(a - 0x4000);
        esi = esi * ebx;
        eax = 0x4000;
        t = tmp;
        eax = eax - (int)r;
        eax = eax * ebp;
        eax = (eax + esi + 0x2000) >> 14;
        return eax + t;
    }
}
