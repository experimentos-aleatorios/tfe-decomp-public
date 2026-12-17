/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x004125f0..0x004126d0 (TU 2, GAME, 212 B code / 224 B span).
 * Draws digit glyphs by repeatedly dividing count by 10, calling fn_4111d0.
 * Stops when count <= 0 or g_00a2d7e4 == 0x310.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

typedef struct S_obj S_obj;

extern unsigned char *g_00a2d7cc;
extern void *g_00a2d7d4;
extern int g_00a2d7e4;
extern int g_00a365dc;
extern unsigned short g_00a365ee;

extern void __fastcall fn_4111d0(
    S_obj *obj, unsigned char flag,
    unsigned char a04, unsigned char a08, unsigned char a0c,
    short a10, short a14, short a18, short a1c,
    unsigned char a20, unsigned char a24, unsigned char a28, unsigned char a2c,
    unsigned char a30, unsigned char a34, unsigned char a38, unsigned char a3c,
    short a40, short a44, void *a48);

void __fastcall t_4125f0(int count, int unused_edx, int y, int x, int unused2)
{
    int i;

    (void)unused_edx;
    (void)unused2;

    i = 0;
    while (count > 0) {
        int digit6;

        digit6 = (count % 10) * 6;
        if (g_00a2d7e4 == 0x310) {
            break;
        }
        fn_4111d0(
            (S_obj *)g_00a2d7cc,
            0,
            0x80, 0x80, 0x80,
            (short)(y - i * 5), (short)x, (short)(y - i * 5 + 6), (short)(x + 10),
            (unsigned char)digit6, 0xF5, (unsigned char)(digit6 + 6),
            0xF5, (unsigned char)digit6, 0xFF, (unsigned char)(digit6 + 6),
            0xFF,
            (short)(g_00a365dc - 1),
            (short)g_00a365ee,
            g_00a2d7d4);
        g_00a2d7cc += 0x28;
        g_00a2d7e4++;
        count /= 10;
        i++;
    }
}
