/* PORT NOTES:
 * Target: PC.EXE VA 0x0044dca0..0x0044dd91 (241 B code / 256 B span), TU 25.
 * __fastcall, 2 stack args (ret 0x8).
 */
typedef struct Entry16 { int field0, field4, field8; short fieldc, fe; }  Entry16;
extern int g_00a2d810; extern unsigned int g_00a36694; extern Entry16 *g_00a36698;
extern int *g_00a3669c; extern int *g_00a366a0; extern int *g_00a366a4;
extern short g_546bd8[9];
extern int g_00546c38, g_00546c3c, g_00546c40;

int __fastcall t_44dca0(int a, int b, int arg0, short arg1)
{
    unsigned int idx;
    int local[8];
    int i, v3c, v0;
    idx = g_00a2d810;
    if (idx < g_00a36694) {
        {   int *p = local;
            for (i = 0; i < 9; i++) ((short *)p)[i] = g_546bd8[i];
            v0 = g_00546c38;
            v3c = g_00546c3c;
            p[7] = g_00546c40;
        }
        g_00a36698[g_00a2d810].field0 = v0;
        g_00a36698[g_00a2d810].field4 = v3c;
        g_00a36698[g_00a2d810].field8 = local[7];
        g_00a36698[g_00a2d810].fieldc = arg1;
        g_00a366a0[g_00a2d810] = a;
        g_00a3669c[g_00a2d810] = b;
        g_00a366a4[g_00a2d810] = arg0;
        idx = ++g_00a2d810;
    }
    return idx;
}
