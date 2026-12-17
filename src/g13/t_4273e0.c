/*
 * src/game/t_4273e0.c -- Clean C reconstruction of 0x004273e0.
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004273e0..0x004274ee (270 B code, 272 B span).
 * - __fastcall: ecx = obj. Prologue sub esp,0x10 + push ebx,esi,edi.
 * - Guards: obj->flag3e>0, obj->f14<=0, obj->field40>0.
 * - Computes 6 scratch globals, calls fn_441530(8); on success copies 3 shorts back.
 * - Else probes fn_4412f0(0, -f14, f18, &local) then fn_427340(obj, &local, f16+20, f16-20).
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
typedef struct Obj4273e0 {
    short state;
    unsigned char pad02[0x12];
    short f14;
    short f16;
    short f18;
    unsigned char pad1a[0x0a];
    short f24;
    short f26;
    short f28;
    unsigned char pad2a[0x14];
    short flag3e;
    int field40;
} Obj4273e0;

extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;

extern int __fastcall fn_441530(int arg);
extern int __fastcall fn_4412f0(int a, int b, int c, void *out);
extern int __fastcall fn_427340(Obj4273e0 *obj, void *out, int high, int low);

unsigned char __fastcall t_4273e0(Obj4273e0 *obj)
{
    int local[4];
    short f14;
    short f18saved;
    short negf14;
    int r;

    if (obj->flag3e <= 0 || obj->f14 > 0 || obj->field40 <= 0)
        return 1;
    f14 = obj->f14;

    f18saved = obj->f18;
    negf14 = (short)-f14;
    g_00a2d880 = (int)obj->f24 + (int)f14;
    g_00a2d884 = (int)obj->f16 - (int)obj->f26;
    g_00a2d888 = (int)obj->f18 - (int)obj->f28;
    g_00a2d890 = (int)obj->f14;
    g_00a2d894 = (int)obj->f16;
    g_00a2d898 = (int)obj->f18;

    if (fn_441530(8)) {
        obj->f14 = (short)g_00a2d880;
        obj->f16 = (short)g_00a2d884;
        obj->f18 = (short)g_00a2d888;
        return 1;
    }

    if (fn_4412f0(0, (int)negf14, (int)f18saved, local)) {
        r = fn_427340(obj, local, (int)obj->f16 + 20, (int)obj->f16 - 20) & 0xff;
        switch (r) {
        case 1:
            return 1;
        case 2:
            obj->state = 0;
            return 2;
        }
    }
    return 0;
}
