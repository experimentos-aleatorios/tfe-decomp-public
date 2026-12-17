/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469910..0x004699ee (222 B code / 224 B span, TU 28, GAME).
 * - __fastcall(ecx=elems, edx=count): triangulates each element fan into g_00732c10,
 *   configures render flags (g_007bce70/74/b8/bc), and dispatches fn_47b4a0.
 * - Note: PC.EXE physically allocates a stack triangle counter ([esp+0], incremented
 *   by c per element via loop-hoisted triCount++), likely a leftover debug stat.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
extern int g_004b7e5c;
extern int g_00510570;
typedef struct Flags {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int rest : 26;
} Flags;
extern Flags g_007bce70;
extern int g_007bce74;
extern int g_007bceb8;
extern int g_007bcebc;
extern unsigned char g_007bce58[];
typedef struct Tri { int a, b, c; } Tri;
extern Tri g_00732c10[];
extern unsigned char g_006b2c10[];

extern void __cdecl fn_47b4a0(void *a, int count, void *b, void *c);

void __fastcall t_469910(void *elems, int count)
{
    int triCount = 0;
    g_00510570 = count;
    g_007bcebc = g_004b7e5c;
    if (count > 0) {
        char *p = (char *)elems + 0x14;
        int n = count;
        do {
            int c = *(int *)p - 2;
            int base = *(int *)(p + 4);
            if (c > 0) {
                int i;
                for (i = 0; i < c; i++) {
                    g_00732c10[i].a = base;
                    g_00732c10[i].b = base + i + 1;
                    g_00732c10[i].c = base + i + 2;
                    triCount++;
                }
            }
            {
                int field00;
                int flags;
                flags = *(int *)(p - 0x10);
                g_007bce70 = *(Flags *)&flags;
                field00 = *(int *)(p - 0x14);
                g_007bce74 = field00;
                if (field00 == -1) {
                    g_007bce70.b1 = 0;
                }
            }
            if (*(int *)(p - 8) >= 0) {
                g_007bce70.b5 = 1;
                g_007bceb8 = *(int *)(p - 8);
            } else {
                g_007bce70.b5 = 0;
            }
            fn_47b4a0(g_007bce58, c, g_00732c10, g_006b2c10);
            p += 0x1c;
            n--;
        } while (n != 0);
    }
}
