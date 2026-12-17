/* probes/r_46de30/cand.c -- Clean C reconstruction of 0x0046de30 (194 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046de30..0x0046def2 (TU 30).
 * - __fastcall(ecx=a, edx=fontName). Loads "SYSFONT" via fn_46d750 when
 *   fontName non-null, else clears g_00a84288. Allocates 0x40000 via
 *   fn_45ec00, inits from g_00a86160->field_2c via fn_46e3d0, clears
 *   g_00a84164/g_00a8447c/g_00a84248, calls fn_45af50(a,0x8000) storing
 *   16-bit result in g_00a84298 and passing to fn_46dd60. Computes signed
 *   (g_00a844a0.field_00 * g_00a844a0.field_14) / 15 into g_00a842a4; if g_00a8673c
 *   calls fn_47db20(&g_00a844a0, val*40, 0). Clears trailing globals.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 */

typedef struct SoundObj {
    int field_00;
    unsigned int field_04;
    unsigned int field_08;
    unsigned int field_0c;
    unsigned int field_10;
    int field_14;
    unsigned int field_18;
    unsigned int field_1c;
    unsigned int field_20;
    unsigned int field_24;
    unsigned int field_28;
    unsigned int field_2c;
    unsigned int field_30;
    unsigned int field_34;
    unsigned int field_38;
    void *field_3c;
    unsigned int field_40;
    unsigned int field_44;
    unsigned int field_48;
} SoundObj;

typedef struct SysObj {
    char pad[0x2c];
    int field_2c;
} SysObj;

extern const char g_004b89e4[];

extern int g_00a84164;
extern int g_00a84248;
extern int g_00a84288;
extern short g_00a84298;
extern int g_00a842a4;
extern int g_00a84474;
extern int g_00a84478;
extern int g_00a8447c;
extern int g_00a8448c;
extern int g_00a84494;
extern SoundObj g_00a844a0;
extern int g_00a844b4;
extern SysObj *g_00a86160;
extern int g_00a8673c;

extern int __fastcall fn_46d750(int name, const char *font);
extern int __fastcall fn_45ec00(int size);
extern void __fastcall fn_46e3d0(int arg);
extern int __fastcall fn_45af50(char *path, unsigned int flags);
extern void __fastcall fn_46dd60(unsigned short arg);
extern void __fastcall fn_47db20(void *p, int size, int arg);

void __fastcall t_46de30(void *a, int fontName)
{
    if (fontName != 0) {
        g_00a84288 = fn_46d750(fontName, g_004b89e4);
    } else {
        g_00a84288 = 0;
    }

    g_00a8448c = fn_45ec00(0x40000);
    fn_46e3d0(g_00a86160->field_2c);

    g_00a84164 = 0;
    g_00a8447c = 0;
    g_00a84248 = 0;

    g_00a84298 = (short)fn_45af50((char *)a, 0x8000);
    fn_46dd60((unsigned short)g_00a84298);

    {
        int val = (g_00a844a0.field_00 * g_00a844a0.field_14) / 15;
        g_00a842a4 = val;

        if (g_00a8673c != 0) {
            fn_47db20(&g_00a844a0, val * 40, 0);
        }
    }

    g_00a84474 = 0;
    g_00a84494 = 0;
    g_00a84478 = 0;
}
