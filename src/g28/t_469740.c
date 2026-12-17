/* PORT NOTES:
 * Target: PC.EXE VA 0x00469740..0x00469910 (TU 28, 455 B code / 464 B span).
 * __fastcall (ecx=recs, edx=count). Match post-flush store order from target.
 */
typedef struct SegRec { int f0; int f1; int f2; int f3; int f4; int f5; int f6; } SegRec;
typedef struct Tri { int a; int b; int c; } Tri;
extern int g_004b7e5c;
extern int g_00510570;
extern unsigned char g_006b2c10[];
extern int g_00776c10[];
extern Tri g_00732c10[];
extern int g_0079ed9c;
extern int g_007bce58;
extern int g_007bce70;
extern int g_007bce74;
extern int g_007bcebc;
extern void __cdecl fn_47b4a0(int *ctx, int count, Tri *tris, unsigned char *verts);

void __fastcall t_469740(SegRec *recs, int count)
{
    SegRec *recs0;
    int key1;
    int num;
    unsigned char *cur;
    int f0;
    int key0;
    int f1;
    int *idx;
    int left;

    recs0 = recs;
    num = 0;
    key1 = -1;
    key0 = -1;
    cur = 0;
    g_00510570 = count;
    g_007bcebc = g_004b7e5c;
    if (count > 0) {
        idx = g_00776c10;
        left = count;
        do {
            SegRec *r;
            int id;
            unsigned char *p;

            r = &recs0[*idx];
            id = r->f6;
            f1 = r->f1;
            f0 = r->f0;
            p = &g_006b2c10[id * 32];

            if ((key0 != f0 || key1 != f1 || r->f2 != 0) && cur != 0) {
                g_007bce70 = key1;
                g_0079ed9c++;
                g_007bce74 = key0;
                if (key0 == -1)
                    g_007bce70 &= ~2;
                fn_47b4a0(&g_007bce58, num, g_00732c10, g_006b2c10);
                num = 0;
                cur = p;
                key0 = f0;
                key1 = f1;
            }

            {
                int n = r->f5 - 2;
                if (n > 0) {
                    int j;

                    for (j = 0; j < n; j++) {
                        g_00732c10[num].a = id;
                        g_00732c10[num].b = id + j + 1;
                        g_00732c10[num].c = id + j + 2;
                        num++;
                    }
                }
            }

            if (cur == 0) {
                cur = &g_006b2c10[r->f6 * 32];
                key0 = f0;
                key1 = f1;
            }

            idx++;
            left--;
        } while (left != 0);
    }

    if (num != 0) {
        g_007bce70 = key1;
        g_007bce74 = key0;
        if (key0 == -1)
            g_007bce70 &= ~2;
        fn_47b4a0(&g_007bce58, num, g_00732c10, g_006b2c10);
    }
}
