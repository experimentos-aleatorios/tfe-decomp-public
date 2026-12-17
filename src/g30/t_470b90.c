/*
 * probes/r_470b90/READABLE.c -- Clean C reconstruction of 0x00470b90 (90 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00470b90 (TU 30, GAME region).
 * - __stdcall: ret $0xe14 (3604 bytes: 45*0x50 buffer + count).
 * - Calls fn_45d8a0(g_007a09bc), loops count times calling
 *   fn_45c4d0(g_00a8646c, g_007a09bc, &buf.e[i], 0, i*10, 0),
 *   then fn_470a00(). Returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct GlyphFont {
    char pad0[0x08];
    int width;
    char pad0c[0x0c];
    unsigned int base;
    unsigned int count;
    unsigned char *advance;
} GlyphFont;

typedef struct Obj45d8a0 {
    char pad0[4];
    int field4;
    int field8;
} Obj45d8a0;

typedef struct Elem50 {
    char data[0x50];
} Elem50;

typedef struct BufE10 {
    Elem50 e[45];
    unsigned int count;
} BufE10;

extern int g_007a09bc;
extern int g_00a8646c;

extern void __fastcall fn_45d8a0(Obj45d8a0 *self);
extern void __fastcall fn_45c4d0(GlyphFont *font, int color, char *text, int x, int a5, int a6);
extern int __fastcall fn_470a00(void);

int __stdcall t_470b90(BufE10 buf)
{
    unsigned int i;

    fn_45d8a0((Obj45d8a0 *)g_007a09bc);

    i = 0;
    if (buf.count > 0) {
        char *p;
        unsigned int y;
        y = 0;
        p = (char *)buf.e;
        do {
            fn_45c4d0((GlyphFont *)g_00a8646c, g_007a09bc, p, 0, (int)y, 0);
            i++;
            y += 10;
            p += 0x50;
        } while (i < buf.count);
    }

    fn_470a00();
    return 1;
}
