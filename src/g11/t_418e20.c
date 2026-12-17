/*
 * probes/r_418e20/READABLE.c -- Clean C reconstruction of 0x00418e20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00418e20..0x00418f10 (242 B code, 256 B span).
 * - Semantics: fn_445a10 fills a short index list; each index selects an
 *   entity (stride 0x24) from g_00a2fa00. Entities whose class flags at 0x18
 *   pass both masks are checked by fn_415b80/fn_414b70, have their activation
 *   parameters copied to globals, flag 0x20 set at offset 0, fn_441530(4)
 *   called, optionally fn_418ae0(idx,0x80,result), then flag 0x20 cleared.
 * - Calling convention: __fastcall (ecx, edx) plus three stack arguments.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS, differing=0; lawcheck --strict-code CLEAN;
 *   verify.py --plant PLANT OK.
 */

typedef struct Entity418E20 {
    unsigned int status;      /* 0x00 */
    unsigned char pad04[6];   /* 0x04..0x09 */
    short field_a;            /* 0x0a */
    short field_c;            /* 0x0c */
    unsigned char pad0e[10];  /* 0x0e..0x17 */
    unsigned int class_flags; /* 0x18 */
    unsigned char pad1c[8];   /* 0x1c..0x23 */
} Entity418E20;               /* sizeof == 0x24 */

extern void __fastcall fn_445a10(int arg, int *count, short *list, int extra);
extern void *__fastcall fn_415b80(int idx, int value);
extern int __fastcall fn_414b70(void *obj);
extern int __fastcall fn_441530(int arg);
extern void __fastcall fn_418ae0(int idx, int value, int result);

extern short g_00a2f280[];
extern Entity418E20 *g_00a2fa00;

extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;

void __fastcall t_418e20(int a, int b, int c, int d, int e)
{
    int count;
    int i;

    count = 0;
    fn_445a10(a - 1, &count, g_00a2f280, b);
    i = 0;
    if (count > 0) {
        short *list = g_00a2f280;
        do {
            int idx = (unsigned short)*list;
            Entity418E20 *ent = &g_00a2fa00[idx];
            unsigned int flags = ent->class_flags;

            if ((flags & 0x22222222u) != 0 && (flags & 0x88888888u) != 0) {
                void *obj = fn_415b80(idx, 0xf0);
                if (obj == 0 || fn_414b70(obj) == 0) {
                    int result;

                    g_00a2d890 = c;
                    g_00a2d894 = d;
                    g_00a2d898 = e;
                    g_00a2d880 = ent->field_a;
                    g_00a2d884 = d;
                    g_00a2d888 = ent->field_c;
                    ent->status |= 0x20u;
                    result = fn_441530(4);
                    if (result == 0) {
                        fn_418ae0(idx, 0x80, result);
                    }
                    ent->status &= ~0x20u;
                }
            }
            i++;
            list++;
        } while (i < count);
    }
}
