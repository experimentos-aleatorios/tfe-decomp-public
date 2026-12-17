/* PORT NOTES:
 * - Target: PC.EXE VA 0x00470af0..0x00470b60 (TU 30, 101 B code / 112 B span).
 * - Two functions packed in one span: t_470af0 + t_470b10.
 * - EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 * - Semantics:
 *   - t_470af0: __fastcall setter storing three byte globals at 0x007a0884..0x007a0886.
 *   - t_470b10: loads g_007a0886 into al, g_007a0884 into cl, calls
 *     fn_4819d0(cl, cl, al), masks result based on g_00a86160->field_2c,
 *     then calls fn_45e470(g_00a86160, 0, 0, width-1, height-1, color) and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 under wibo 1.2.0.
 */

typedef struct Surface {
    int field_00;
    int width;
    int height;
    int field_0c;
    unsigned int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
} Surface;

extern unsigned char g_007a0884;
extern unsigned char g_007a0885;
extern unsigned char g_007a0886;
extern Surface *g_00a86160;

extern unsigned int __fastcall fn_4819d0(unsigned char ecx, unsigned char edx, unsigned char arg);
extern void __fastcall fn_45e470(Surface *s, int x1, int y1, int x2, int y2, unsigned int color);

void __fastcall t_470af0(unsigned char a, unsigned char b, unsigned char c)
{
    g_007a0884 = a;
    g_007a0885 = b;
    g_007a0886 = c;
}

int t_470b10(void)
{
    unsigned int color;
    Surface *s;

    color = fn_4819d0(g_007a0884, g_007a0884, g_007a0886);
    s = g_00a86160;
    if (s->field_2c == 16) {
        color &= 0xf7def7deu;
    } else {
        color &= 0x7bde7bdeu;
    }
    fn_45e470(s, 0, 0, s->width - 1, s->height - 1, color);
    return 1;
}