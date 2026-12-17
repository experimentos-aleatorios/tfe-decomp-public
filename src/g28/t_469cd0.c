/*
 * src/g28/t_469cd0.c -- Clean C reconstruction of 0x00469cd0 (584 B / 592 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469cd0..0x00469f20 (TU 28, GAME).
 * - Semantics: Decodes XOR-obfuscated polygon vertex slot pointers/colors into
 *   a 20-pointer clipping buffer (slots[20]), counts slots with z <= 0.5f,
 *   optionally clips via fn_47a310(fn_479c50, slots, count, 0.5f), optionally
 *   normalizes slot-0 Z via fn_469ad0 when it equals 10.0f, then emits polygon
 *   header and vertex records into g_0073ec10 / g_006b2c10.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Cmd469cd0 {
    unsigned char pad0[4];
    unsigned char b4;
    unsigned char b5;
    unsigned char b6;
    unsigned char pad7;
    unsigned int p8;
    unsigned char bc;
    unsigned char bd;
    unsigned char be;
    unsigned char padf;
    unsigned int p10;
    unsigned char b14;
    unsigned char b15;
    unsigned char b16;
    unsigned char pad17;
    unsigned int p18;
    unsigned char b1c;
    unsigned char b1d;
    unsigned char b1e;
    unsigned char pad1f;
    unsigned int p20;
} Cmd469cd0;

typedef struct Slot469cd0 {
    float f0;
    float f4;
    float f8;
    unsigned char padc[8];
    float f14;
    unsigned char pad18[12];
    unsigned char b24;
    unsigned char b25;
    unsigned char b26;
    unsigned char b27;
} Slot469cd0;

typedef struct FxRec {
    int f00;
    int f04;
    int f08;
    unsigned char pad0c[8];
    int count;
    int start;
} FxRec;

typedef struct OutRec {
    float f0;
    float f4;
    float f8;
    float f0c;
    int color;
    unsigned char pad14[12];
} OutRec;

typedef int (__stdcall *MergeFn)(int);

extern int g_004b7e60;
extern int g_004b7e68;
extern int g_004b7e6c;
extern int g_004b7e80;
extern int g_0079eda0;
extern int g_0079edac;
extern float g_0069e280;
extern const float g_004aa414;
extern const float g_004aa418;
extern OutRec g_006b2c10[];
extern FxRec g_0073ec10[];

extern float __stdcall fn_469ad0(float x);
extern int __fastcall fn_47a310(MergeFn merge, Slot469cd0 **arr, int n, float thr);
extern int __fastcall fn_47bc20(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
extern int __stdcall fn_479c50(int x);

int __fastcall t_469cd0(Cmd469cd0 *cmd, int count, int stackArg)
{
    Slot469cd0 *slots[20];
    Slot469cd0 *s;
    Slot469cd0 **p;
    int hitCount;
    int doNorm;
    int n;
    float f;
    float z;
    unsigned char g, r, b;

    if (g_004b7e6c == 0) {
        if (count == 3)
            goto ret0;
    }
    if (g_004b7e68 == 0) {
        if (count == 4)
            return 0;
    }
    if (g_004b7e60 == 0)
        return 0;

    slots[0] = (Slot469cd0 *)(cmd->p8 ^ 0xa5a5a5a5u);
    slots[1] = (Slot469cd0 *)(cmd->p10 ^ 0xa5a5a5a5u);
    if (count == 3) {
        slots[2] = (Slot469cd0 *)(cmd->p18 ^ 0xa5a5a5a5u);
    } else {
        slots[3] = (Slot469cd0 *)(cmd->p18 ^ 0xa5a5a5a5u);
        slots[2] = (Slot469cd0 *)(cmd->p20 ^ 0xa5a5a5a5u);
    }

    b = cmd->b6;
    g = cmd->b5;
    r = cmd->b4;
    s = slots[0];
    s->b24 = r;
    s->b25 = g;
    s->b26 = b;
    b = cmd->be;
    g = cmd->bd;
    r = cmd->bc;
    s = slots[1];
    s->b24 = r;
    s->b25 = g;
    s->b26 = b;

    if (count == 3) {
        unsigned char t16 = cmd->b16, t15 = cmd->b15;
        s = slots[2];
        s->b24 = cmd->b14;
        s->b25 = t15;
        s->b26 = t16;
    } else {
        {
            unsigned char t1c = cmd->b1c, t1e = cmd->b1e;
            g = cmd->b1d;
            s = slots[2];
            s->b24 = t1c;
            s->b25 = g;
            s->b26 = t1e;
        }
        {
            unsigned char t16 = cmd->b16, t15 = cmd->b15;
            s = slots[3];
            s->b24 = cmd->b14;
            s->b25 = t15;
            s->b26 = t16;
        }
    }

    hitCount = 0;
    if (count > 0) {
        p = &slots[0];
        n = count;
        do {
            if (!((*p)->f14 > g_004aa414))
                hitCount++;
            p++;
        } while (--n);
    }
    if (hitCount == count)
        goto ret0;

    if (hitCount != 0)
        count = fn_47a310(fn_479c50, slots, count, 0.5f);

    doNorm = 0;
    if (slots[0]->f8 == g_004aa418) {
        doNorm = 1;
        f = fn_469ad0((float)stackArg);
    }

    g_0073ec10[g_0079eda0].start = g_0079edac;
    g_0073ec10[g_0079eda0].f00 = -1;
    g_0073ec10[g_0079eda0].count = count;
    g_0073ec10[g_0079eda0].f04 = g_004b7e80;
    g_0073ec10[g_0079eda0].f08 = 0;

    if (count > 0) {
        p = slots;
        do {
            s = *p;
            z = s->f0;
            g_006b2c10[g_0079edac].f0 = z;
            z = s->f4;
            g_006b2c10[g_0079edac].f4 = z;
            if (doNorm == 0)
                g_006b2c10[g_0079edac].f0c = s->f8 * g_0069e280;
            else
                g_006b2c10[g_0079edac].f0c = f * g_0069e280;
            g_006b2c10[g_0079edac].color = fn_47bc20(
                s->b24 >> 2, s->b25 >> 2, s->b26 >> 2, 0);
            g_0079edac++;
            p++;
        } while (--count);
    }
    g_0079eda0++;
    return 1;

ret0:
    return 0;
}
