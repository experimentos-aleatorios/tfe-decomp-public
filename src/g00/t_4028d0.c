/*
 * cand.c -- Clean C reconstruction of 0x004028d0 (79 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004028d0..0x00402920 (TU 0, GAME).
 * - Semantics: Looks up resource by name (fn_402840). If found, queries count
 *   (fn_409050), iterates (count>>5) entries calling fn_4575d0(obj, arg2, arg3+i)
 *   advancing obj by 0x20 each iteration, then calls fn_408fa0 on original obj.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void * __fastcall fn_402840(const char *name);
extern int __fastcall fn_409050(void *key);
extern int __fastcall fn_4575d0(void *obj, int a, int b);
extern void __fastcall fn_408fa0(void *obj);

void __fastcall t_4028d0(const char *name, short arg2, short arg3)
{
    char *obj;
    unsigned int count;
    char *orig;
    int a2;
    int i;

    obj = (char *)fn_402840(name);
    if (obj == 0)
        return;

    count = (unsigned int)fn_409050(obj);
    orig = obj;
    count >>= 5;
    if (count != 0) {
        a2 = (short)arg2;
        i = (short)arg3;
        do {
            fn_4575d0(obj, a2, i);
            i++;
            obj += 0x20;
            count--;
        } while (count != 0);
    }
    fn_408fa0(orig);
}