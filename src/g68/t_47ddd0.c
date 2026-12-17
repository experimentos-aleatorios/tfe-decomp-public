/* PORT NOTES */
extern int g_00a84150;
extern int g_00a84244;
extern int g_00a84290;
extern int g_00a842bc;
extern int g_00a844f0;

typedef struct Header { int a; int b; int c; } Header;

void __fastcall t_47ddd0(Header *p)
{
    int a = p->a;
    int b = p->b;
    int c = p->c;

    g_00a84244 = (int)p + 0xc;
    g_00a84150 = (int)p + a + 0xc;
    g_00a842bc = (int)p + a + b + 0xc;
    g_00a84290 = (int)p + a + b + c + 0x10;
    g_00a844f0 = *(int *)((int)p + a + b + c + 0xc);
}
