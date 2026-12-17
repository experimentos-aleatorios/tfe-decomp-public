/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00401730..0x004017a0 (97 B code / 112 B span), TU 0 (GAME).
 * - Function: __fastcall t_401730(const char *name, u16 b, u16 c), ret $4.
 * - Lookup name via fn_402840; if found, n = fn_409050(p)>>5; loop n times calling
 *   fn_4575d0(p, b, c++) with p+=32; then fn_408fa0(orig).
 */

typedef unsigned short u16;
typedef unsigned int u32;

extern void * __fastcall fn_402840(const char *name);
extern unsigned int __fastcall fn_409050(void *p);
extern int __fastcall fn_4575d0(void *p, int b, int c);
extern void __fastcall fn_408fa0(void *p);

void __fastcall t_401730(const char *name, u16 b, u16 c)
{
    unsigned char *p;

    p = (unsigned char *)fn_402840(name);
    if (p != 0) {
        unsigned char *orig;
        unsigned int n;

        n = fn_409050(p) >> 5;
        orig = p;
        if (n != 0) {
            int bb;
            int cc;

            bb = (int)b;
            cc = (int)c;
            do {
                fn_4575d0(p, bb, cc);
                cc++;
                p += 32;
                n--;
            } while (n != 0);
        }
        fn_408fa0(orig);
    }
}
