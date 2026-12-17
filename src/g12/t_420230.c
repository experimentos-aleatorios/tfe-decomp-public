/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00420230..0x004202b7 (TU 12).
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

typedef struct Obj {
    unsigned char pad0[0x18];
    struct Obj *next;
    unsigned char pad1c[0x248 - 0x1c];
    unsigned int flags248;
    unsigned char pad24c[0x304 - 0x24c];
    unsigned char field304;
} Obj;

extern unsigned int *g_004b5c58;
extern unsigned char g_00a5c7b4;

extern int __fastcall fn_42f060(Obj *a, Obj *b);
extern int __fastcall fn_41ae40(int x);
extern void __fastcall fn_44c210(Obj *obj);
extern void __fastcall fn_44c2e0(Obj *obj);
extern void __fastcall fn_420630(Obj *obj);
extern void __fastcall fn_4202c0(Obj *obj, int arg2, int arg3);

short __fastcall t_420230(Obj *obj)
{
    if (*g_004b5c58 & 0x40000000)
        return 0;
    {
        int val;
        val = fn_41ae40(fn_42f060(obj, obj->next));
        if (obj->flags248 & 0x200)
            fn_44c210(obj);
        if (obj->flags248 & 0x100)
            fn_44c2e0(obj);
        if (g_00a5c7b4 & 0x54) {
            unsigned char al = obj->field304;
            if (al != 0x27 && al != 0x0a && al != 0x0b) {
                fn_420630(obj);
            }
        } else {
            fn_4202c0(obj, val, 0);
        }
        return 1;
    }
}
