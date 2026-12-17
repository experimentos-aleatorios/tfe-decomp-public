/*
 * src/g28/t_469af0.c -- Clean C reconstruction of 0x00469af0 (469 B code / 480 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469af0..0x00469CD0 (TU 28, GAME).
 * - Semantics: Flat-shaded polygon submission (twin of t_469cd0). Decodes 3 or 4
 *   XOR-obfuscated vertex pointers into a 20-slot clipping buffer, counts
 *   vertices with z <= 0.5f, clips via fn_47a310(fn_47a100, ...), normalizes Z
 *   via fn_469ad0 when slot-0 z == 10.0f, converts flat RGB via fn_47bc20, and
 *   appends the polygon header and vertex records to g_0073ec10 / g_006b2c10.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Cmd469af0 {
    unsigned char pad0[4];
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char pad7;
    unsigned int p8;
    unsigned int pc;
    unsigned int p10;
    unsigned int p14;
} Cmd469af0;

typedef struct Slot469af0 {
    float f0;
    float f4;
    float f8;
    unsigned char padc[8];
    float f14;
} Slot469af0;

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

extern int g_004b7e68;
extern int g_004b7e6c;
extern int g_004b7e74;
extern int g_0079ed94;
extern int g_0079eda0;
extern int g_0079edac;
extern float g_0069e280;
extern float g_0069e284;
extern const float g_004aa414;
extern const float g_004aa418;
extern OutRec g_006b2c10[];
extern FxRec g_0073ec10[];

extern float __stdcall fn_469ad0(float x);
extern int __fastcall fn_47a310(MergeFn merge, Slot469af0 **arr, int n, float thr);
extern int __fastcall fn_47bc20(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
extern int __stdcall fn_47a100(int x);

int __fastcall t_469af0(Cmd469af0 *cmd, int count, int stackArg)
{
    Slot469af0 *slots[20];
    Slot469af0 *s;
    int hitCount;
    int doNorm;
    int n;
    int color;
    float f;
    float z;

    if (g_004b7e6c == 0) {
        if (count == 3)
            goto ret0;
    }
    if (g_004b7e68 == 0) {
        if (count == 4)
            goto ret0;
    }
    if (g_004b7e74 == 0)
        return 0;

    slots[0] = (Slot469af0 *)(cmd->p8 ^ 0xa5a5a5a5u);
    slots[1] = (Slot469af0 *)(cmd->pc ^ 0xa5a5a5a5u);
    if (count == 3) {
        slots[2] = (Slot469af0 *)(cmd->p10 ^ 0xa5a5a5a5u);
    } else {
        slots[3] = (Slot469af0 *)(cmd->p10 ^ 0xa5a5a5a5u);
        slots[2] = (Slot469af0 *)(cmd->p14 ^ 0xa5a5a5a5u);
    }

    hitCount = 0;
    for (n = 0; n < count; n++) {
        if (!(slots[n]->f14 > g_004aa414))
            hitCount++;
    }
    if (hitCount == count)
        goto ret0;

    if (hitCount != 0)
        count = fn_47a310(fn_47a100, slots, count, 0.5f);

    doNorm = 0;
    if (slots[0]->f8 == g_004aa418) {
        doNorm = 1;
        f = fn_469ad0((float)stackArg);
    }

    g_0073ec10[g_0079eda0].start = g_0079edac;
    g_0073ec10[g_0079eda0].f00 = -1;
    g_0073ec10[g_0079eda0].count = count;
    g_0073ec10[g_0079eda0].f04 = g_0079ed94;
    g_0073ec10[g_0079eda0].f08 = 0;

    color = fn_47bc20(cmd->r >> 2, cmd->g >> 2, cmd->b >> 2, 0);

    for (n = 0; n < count; n++) {
        s = slots[n];
        z = s->f0;
        g_006b2c10[g_0079edac].f0 = z;
        z = s->f4;
        g_006b2c10[g_0079edac].f4 = z;
        if (doNorm == 0)
            g_006b2c10[g_0079edac].f0c = s->f8 * g_0069e280;
        else
            g_006b2c10[g_0079edac].f0c = f * g_0069e284;
        g_006b2c10[g_0079edac].color = color;
        g_0079edac++;
    }
    g_0079eda0++;
    return 1;

ret0:
    return 0;
}
